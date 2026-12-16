# Iberia Broker Container

Every change to a iberia broker container is written to the audit table with the user id and a timestamp.
Finance reconciles the iberia broker container totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| broker ref | str | 16 |
| peril code | code | 4 |
| line count | int | 5 |
| net amount | dec | 15 |
| remarks | str | 120 |
| country code | code | 2 |
| created ts | ts | 26 |
| effective date | date | 8 |
| port of loading | str | 5 |
| expiry date | date | 8 |
| tax amount | dec | 13 |
| sum insured | dec | 15 |

Owner: Claims team.
