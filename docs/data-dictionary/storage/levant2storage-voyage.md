# Levant2Storage Voyage

Every change to a levant2storage voyage is written to the audit table with the user id and a timestamp.
Every change to a levant2storage voyage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| storage ref | str | 10 |
| cargo class | code | 4 |
| lien flag | bool | 1 |
| remarks | str | 120 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| expiry date | date | 8 |
| updated ts | ts | 26 |
| insured name | str | 60 |
| vessel name | str | 40 |
| sum insured | dec | 15 |

Owner: Finance team.
