# Apac1Broker Voyage

The nightly batch picks up open apac1broker voyage records and carries them into the bordereau extract.
Finance reconciles the apac1broker voyage totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| broker ref | str | 16 |
| remarks | str | 120 |
| container count | int | 5 |
| cancelled flag | bool | 1 |
| approved flag | bool | 1 |
| effective date | date | 8 |
| port of discharge | str | 5 |
| quantity | int | 9 |
| line count | int | 5 |
| treaty ref | str | 12 |
| lien flag | bool | 1 |

Owner: Claims team.
