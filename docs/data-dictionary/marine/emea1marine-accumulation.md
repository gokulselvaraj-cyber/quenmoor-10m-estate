# Emea1Marine Accumulation

Every change to a emea1marine accumulation is written to the audit table with the user id and a timestamp.
Every change to a emea1marine accumulation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| marine ref | str | 16 |
| broker ref | str | 14 |
| peril code | code | 4 |
| country code | code | 2 |
| updated ts | ts | 26 |
| cargo class | code | 4 |
| port of loading | str | 5 |
| vessel name | str | 40 |
| reserve amount | dec | 15 |

Owner: Underwriting team.
