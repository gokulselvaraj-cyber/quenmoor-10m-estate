# Amer1Offshore Coverage

The amer1offshore coverage is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a amer1offshore coverage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| offshore ref | str | 10 |
| contact email | str | 80 |
| settlement date | date | 8 |
| line count | int | 5 |
| deductible amount | dec | 15 |
| expiry date | date | 8 |
| gross amount | dec | 15 |
| reserve amount | dec | 15 |
| net amount | dec | 15 |
| insured name | str | 60 |

Owner: Underwriting team.
