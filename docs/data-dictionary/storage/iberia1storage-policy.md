# Iberia1Storage Policy

Finance reconciles the iberia1storage policy totals against the ledger at the end of each period.
The iberia1storage policy is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| storage ref | str | 16 |
| created by | str | 12 |
| surveyor ref | str | 12 |
| broker ref | str | 14 |
| gross weight kg | dec | 11 |
| gross amount | dec | 15 |
| vessel name | str | 40 |
| port of discharge | str | 5 |
| lien flag | bool | 1 |
| contact email | str | 80 |
| net amount | dec | 15 |

Owner: Claims team.
