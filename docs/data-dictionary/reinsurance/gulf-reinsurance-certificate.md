# Gulf Reinsurance Certificate

Underwriting authority limits apply to the gulf reinsurance certificate; amounts above the limit go to a referral queue.
Finance reconciles the gulf reinsurance certificate totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| reinsurance ref | str | 10 |
| broker ref | str | 14 |
| peril code | code | 4 |
| created by | str | 12 |
| status code | code | 3 |
| port of discharge | str | 5 |
| gross weight kg | dec | 11 |
| approved flag | bool | 1 |
| effective date | date | 8 |
| quantity | int | 9 |

Owner: Claims team.
