# Levant Marine Cession

The levant marine cession is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a levant marine cession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| marine ref | str | 10 |
| settlement date | date | 8 |
| surveyor ref | str | 12 |
| insured name | str | 60 |
| remarks | str | 120 |
| sum insured | dec | 15 |
| line count | int | 5 |
| tax amount | dec | 13 |
| expiry date | date | 8 |
| deductible amount | dec | 15 |

Owner: Reinsurance team.
