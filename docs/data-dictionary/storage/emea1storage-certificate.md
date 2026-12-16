# Emea1Storage Certificate

The emea1storage certificate is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a emea1storage certificate is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| storage ref | str | 10 |
| peril code | code | 4 |
| reserve amount | dec | 15 |
| container count | int | 5 |
| updated ts | ts | 26 |
| port of loading | str | 5 |
| expiry date | date | 8 |
| surveyor ref | str | 12 |
| approved flag | bool | 1 |
| country code | code | 2 |
| settlement date | date | 8 |
| vessel name | str | 40 |
| insured name | str | 60 |

Owner: Reinsurance team.
