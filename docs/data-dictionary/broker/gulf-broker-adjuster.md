# Gulf Broker Adjuster

Every change to a gulf broker adjuster is written to the audit table with the user id and a timestamp.
Finance reconciles the gulf broker adjuster totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| broker ref | str | 12 |
| container count | int | 5 |
| insured name | str | 60 |
| created ts | ts | 26 |
| contact email | str | 80 |
| treaty ref | str | 12 |
| country code | code | 2 |
| port of discharge | str | 5 |
| lien flag | bool | 1 |
| sum insured | dec | 15 |
| port of loading | str | 5 |
| voyage ref | str | 16 |
| expiry date | date | 8 |

Owner: Operations team.
