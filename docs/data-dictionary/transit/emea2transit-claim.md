# Emea2Transit Claim

Underwriting authority limits apply to the emea2transit claim; amounts above the limit go to a referral queue.
Finance reconciles the emea2transit claim totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| transit ref | str | 16 |
| remarks | str | 120 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |
| port of discharge | str | 5 |
| container count | int | 5 |
| gross amount | dec | 15 |
| vessel name | str | 40 |
| broker ref | str | 14 |

Owner: Finance team.
