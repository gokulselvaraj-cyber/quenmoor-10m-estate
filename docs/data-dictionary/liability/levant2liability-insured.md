# Levant2Liability Insured

The levant2liability insured is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open levant2liability insured records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| liability ref | str | 12 |
| expiry date | date | 8 |
| vessel name | str | 40 |
| port of loading | str | 5 |
| updated ts | ts | 26 |
| peril code | code | 4 |
| rate pct | dec | 7 |
| deductible amount | dec | 15 |
| remarks | str | 120 |
| surveyor ref | str | 12 |
| settlement date | date | 8 |

Owner: Underwriting team.
