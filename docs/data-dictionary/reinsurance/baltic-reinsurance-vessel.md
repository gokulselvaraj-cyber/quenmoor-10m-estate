# Baltic Reinsurance Vessel

Every change to a baltic reinsurance vessel is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the baltic reinsurance vessel; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| reinsurance ref | str | 16 |
| gross amount | dec | 15 |
| deductible amount | dec | 15 |
| updated ts | ts | 26 |
| net amount | dec | 15 |
| voyage ref | str | 16 |
| broker ref | str | 14 |
| port of discharge | str | 5 |
| gross weight kg | dec | 11 |
| approved flag | bool | 1 |
| peril code | code | 4 |

Owner: Finance team.
