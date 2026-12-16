# Amer Broker Warranty

Every change to a amer broker warranty is written to the audit table with the user id and a timestamp.
The amer broker warranty is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| broker ref | str | 10 |
| surveyor ref | str | 12 |
| created by | str | 12 |
| country code | code | 2 |
| reserve amount | dec | 15 |
| line count | int | 5 |
| container count | int | 5 |
| treaty ref | str | 12 |
| created ts | ts | 26 |
| tax amount | dec | 13 |

Owner: Underwriting team.
