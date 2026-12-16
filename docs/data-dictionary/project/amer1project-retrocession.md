# Amer1Project Retrocession

Every change to a amer1project retrocession is written to the audit table with the user id and a timestamp.
The nightly batch picks up open amer1project retrocession records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| project ref | str | 10 |
| country code | code | 2 |
| deductible amount | dec | 15 |
| cargo class | code | 4 |
| insured name | str | 60 |
| updated ts | ts | 26 |
| port of discharge | str | 5 |
| gross weight kg | dec | 11 |
| status code | code | 3 |
| line count | int | 5 |
| expiry date | date | 8 |

Owner: Underwriting team.
