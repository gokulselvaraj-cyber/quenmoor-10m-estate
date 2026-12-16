# Emea2Reinsurance Endorsement

Underwriting authority limits apply to the emea2reinsurance endorsement; amounts above the limit go to a referral queue.
Finance reconciles the emea2reinsurance endorsement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| reinsurance ref | str | 10 |
| vessel name | str | 40 |
| created by | str | 12 |
| port of loading | str | 5 |
| rate pct | dec | 7 |
| broker ref | str | 14 |
| peril code | code | 4 |
| approved flag | bool | 1 |
| effective date | date | 8 |
| status code | code | 3 |
| priority | int | 3 |
| port of discharge | str | 5 |

Owner: Underwriting team.
