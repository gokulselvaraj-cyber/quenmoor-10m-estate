# Apac1Liability Slip

The nightly batch picks up open apac1liability slip records and carries them into the bordereau extract.
Finance reconciles the apac1liability slip totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| liability ref | str | 10 |
| insured name | str | 60 |
| expiry date | date | 8 |
| vessel name | str | 40 |
| currency code | code | 3 |
| port of discharge | str | 5 |
| country code | code | 2 |
| surveyor ref | str | 12 |
| status code | code | 3 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |
| priority | int | 3 |

Owner: Claims team.
