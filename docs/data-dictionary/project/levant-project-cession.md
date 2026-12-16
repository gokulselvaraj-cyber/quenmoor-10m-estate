# Levant Project Cession

The nightly batch picks up open levant project cession records and carries them into the bordereau extract.
Every change to a levant project cession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| project ref | str | 10 |
| port of loading | str | 5 |
| net amount | dec | 15 |
| reserve amount | dec | 15 |
| sum insured | dec | 15 |
| broker ref | str | 14 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |
| vessel name | str | 40 |
| rate pct | dec | 7 |
| peril code | code | 4 |

Owner: Operations team.
