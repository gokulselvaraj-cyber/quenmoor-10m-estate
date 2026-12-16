# Apac1Storage Allocation

Every change to a apac1storage allocation is written to the audit table with the user id and a timestamp.
The nightly batch picks up open apac1storage allocation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| storage ref | str | 12 |
| updated ts | ts | 26 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| priority | int | 3 |
| gross amount | dec | 15 |
| port of loading | str | 5 |
| lien flag | bool | 1 |
| container count | int | 5 |
| voyage ref | str | 16 |
| approved flag | bool | 1 |
| line count | int | 5 |
| rate pct | dec | 7 |

Owner: Underwriting team.
