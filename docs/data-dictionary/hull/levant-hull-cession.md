# Levant Hull Cession

The nightly batch picks up open levant hull cession records and carries them into the bordereau extract.
Underwriting authority limits apply to the levant hull cession; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| hull ref | str | 10 |
| peril code | code | 4 |
| settlement date | date | 8 |
| updated ts | ts | 26 |
| line count | int | 5 |
| country code | code | 2 |
| approved flag | bool | 1 |
| insured name | str | 60 |
| port of discharge | str | 5 |
| sum insured | dec | 15 |
| vessel name | str | 40 |
| rate pct | dec | 7 |
| expiry date | date | 8 |

Owner: Reinsurance team.
