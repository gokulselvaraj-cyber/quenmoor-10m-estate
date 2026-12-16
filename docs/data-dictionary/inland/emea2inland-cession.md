# Emea2Inland Cession

Finance reconciles the emea2inland cession totals against the ledger at the end of each period.
Every change to a emea2inland cession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| inland ref | str | 12 |
| effective date | date | 8 |
| sum insured | dec | 15 |
| expiry date | date | 8 |
| gross weight kg | dec | 11 |
| container count | int | 5 |
| tax amount | dec | 13 |
| broker ref | str | 14 |
| port of loading | str | 5 |
| country code | code | 2 |
| port of discharge | str | 5 |

Owner: Reinsurance team.
