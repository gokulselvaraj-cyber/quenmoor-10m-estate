# Emea Liability Cession

Every change to a emea liability cession is written to the audit table with the user id and a timestamp.
Finance reconciles the emea liability cession totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| liability ref | str | 12 |
| country code | code | 2 |
| priority | int | 3 |
| currency code | code | 3 |
| created by | str | 12 |
| sum insured | dec | 15 |
| net amount | dec | 15 |
| container count | int | 5 |
| port of loading | str | 5 |

Owner: Claims team.
