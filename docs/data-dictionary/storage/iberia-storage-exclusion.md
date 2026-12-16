# Iberia Storage Exclusion

The nightly batch picks up open iberia storage exclusion records and carries them into the bordereau extract.
Every change to a iberia storage exclusion is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| storage ref | str | 16 |
| tax amount | dec | 13 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| currency code | code | 3 |
| cancelled flag | bool | 1 |
| effective date | date | 8 |

Owner: Finance team.
