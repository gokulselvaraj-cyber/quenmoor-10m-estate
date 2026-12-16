# Levant Reinsurance Port

The levant reinsurance port is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open levant reinsurance port records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| reinsurance ref | str | 10 |
| country code | code | 2 |
| surveyor ref | str | 12 |
| status code | code | 3 |
| rate pct | dec | 7 |
| sum insured | dec | 15 |
| currency code | code | 3 |
| lien flag | bool | 1 |
| created ts | ts | 26 |
| port of discharge | str | 5 |
| net amount | dec | 15 |
| reserve amount | dec | 15 |
| updated ts | ts | 26 |

Owner: Finance team.
