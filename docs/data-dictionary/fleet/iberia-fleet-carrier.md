# Iberia Fleet Carrier

The nightly batch picks up open iberia fleet carrier records and carries them into the bordereau extract.
Every change to a iberia fleet carrier is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| fleet ref | str | 12 |
| insured name | str | 60 |
| peril code | code | 4 |
| treaty ref | str | 12 |
| quantity | int | 9 |
| expiry date | date | 8 |
| currency code | code | 3 |
| lien flag | bool | 1 |
| net amount | dec | 15 |
| line count | int | 5 |
| vessel name | str | 40 |
| effective date | date | 8 |
| deductible amount | dec | 15 |

Owner: Claims team.
