# Levant2Inland Port

The nightly batch picks up open levant2inland port records and carries them into the bordereau extract.
Underwriting authority limits apply to the levant2inland port; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| inland ref | str | 10 |
| net amount | dec | 15 |
| settlement date | date | 8 |
| gross amount | dec | 15 |
| cargo class | code | 4 |
| updated ts | ts | 26 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |

Owner: Finance team.
