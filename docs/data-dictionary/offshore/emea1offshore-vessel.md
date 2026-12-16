# Emea1Offshore Vessel

The emea1offshore vessel is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a emea1offshore vessel is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| offshore ref | str | 16 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |
| deductible amount | dec | 15 |
| insured name | str | 60 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| settlement date | date | 8 |
| port of loading | str | 5 |
| expiry date | date | 8 |
| broker ref | str | 14 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |

Owner: Claims team.
