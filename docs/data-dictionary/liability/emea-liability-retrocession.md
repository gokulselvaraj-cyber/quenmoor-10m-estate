# Emea Liability Retrocession

Every change to a emea liability retrocession is written to the audit table with the user id and a timestamp.
Finance reconciles the emea liability retrocession totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| liability ref | str | 10 |
| port of discharge | str | 5 |
| remarks | str | 120 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| sum insured | dec | 15 |
| surveyor ref | str | 12 |
| effective date | date | 8 |
| approved flag | bool | 1 |
| updated ts | ts | 26 |
| vessel name | str | 40 |

Owner: Operations team.
