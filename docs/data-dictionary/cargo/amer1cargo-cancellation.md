# Amer1Cargo Cancellation

The nightly batch picks up open amer1cargo cancellation records and carries them into the bordereau extract.
Every change to a amer1cargo cancellation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| cargo ref | str | 12 |
| port of discharge | str | 5 |
| reserve amount | dec | 15 |
| insured name | str | 60 |
| net amount | dec | 15 |
| settlement date | date | 8 |
| created ts | ts | 26 |
| status code | code | 3 |
| port of loading | str | 5 |
| gross amount | dec | 15 |
| lien flag | bool | 1 |
| quantity | int | 9 |
| peril code | code | 4 |

Owner: Reinsurance team.
