# Amer1Project Vessel

Finance reconciles the amer1project vessel totals against the ledger at the end of each period.
Every change to a amer1project vessel is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| project ref | str | 12 |
| sum insured | dec | 15 |
| port of discharge | str | 5 |
| country code | code | 2 |
| approved flag | bool | 1 |
| container count | int | 5 |
| lien flag | bool | 1 |
| effective date | date | 8 |
| port of loading | str | 5 |
| broker ref | str | 14 |

Owner: Reinsurance team.
