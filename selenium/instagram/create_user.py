from selenium import webdriver
from selenium.webdriver.common.by import By
import argparse

# python create_user.py --email --username test --password test

class Instagram(webdriver.Chrome):

    def signup_page(self):
        self.get("https://www.instagram.com/")
        emailField = self.find_element(By.CSS_SELECTOR, "#mount_0_0_0v > div > div > div.x9f619.x1n2onr6.x1ja2u2z > div > div > div.x78zum5.xdt5ytf.x1t2pt76.x1n2onr6.x1ja2u2z.x10cihs4 > div.x9f619.xvbhtw8.x78zum5.x168nmei.x13lgxp2.x5pf9jr.xo71vjh.x1uhb9sk.x1plvlek.xryxfnj.x1c4vz4f.x2lah0s.x1q0g3np.xqjyukv.x1qjc9v5.x1oa3qoh.x1qughib > div > section > main > div > div > div:nth-child(1) > div:nth-child(2) > div > form > div:nth-child(4) > div > label > input")
        emailField.send_keys("pixelpioneer@tuta.com")
        passwordField = self.find_element(By.CSS_SELECTOR, "#mount_0_0_0v > div > div > div.x9f619.x1n2onr6.x1ja2u2z > div > div > div.x78zum5.xdt5ytf.x1t2pt76.x1n2onr6.x1ja2u2z.x10cihs4 > div.x9f619.xvbhtw8.x78zum5.x168nmei.x13lgxp2.x5pf9jr.xo71vjh.x1uhb9sk.x1plvlek.xryxfnj.x1c4vz4f.x2lah0s.x1q0g3np.xqjyukv.x1qjc9v5.x1oa3qoh.x1qughib > div > section > main > div > div > div:nth-child(1) > div:nth-child(2) > div > form > div:nth-child(5) > div > label > input")

def main():
    parser = argparse.ArgumentParser(description="A simple argparse example.")
    