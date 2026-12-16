# Amer Transit Rate

The amer transit rate is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a amer transit rate is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| transit ref | str | 16 |
| net amount | dec | 15 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |
| reserve amount | dec | 15 |
| port of discharge | str | 5 |
| treaty ref | str | 12 |
| country code | code | 2 |
| peril code | code | 4 |
| insured name | str | 60 |
| gross weight kg | dec | 11 |
| created ts | ts | 26 |

Owner: Underwriting team.
