# Hull Instalment

Every change to a hull instalment is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the hull instalment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| hull ref | str | 16 |
| cancelled flag | bool | 1 |
| country code | code | 2 |
| deductible amount | dec | 15 |
| port of loading | str | 5 |
| treaty ref | str | 12 |
| line count | int | 5 |
| expiry date | date | 8 |

Owner: Finance team.
