# Iberia1Broker Slip

Finance reconciles the iberia1broker slip totals against the ledger at the end of each period.
Finance reconciles the iberia1broker slip totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| broker ref | str | 10 |
| vessel name | str | 40 |
| lien flag | bool | 1 |
| container count | int | 5 |
| reserve amount | dec | 15 |
| gross weight kg | dec | 11 |
| effective date | date | 8 |
| sum insured | dec | 15 |
| port of discharge | str | 5 |
| country code | code | 2 |

Owner: Reinsurance team.
