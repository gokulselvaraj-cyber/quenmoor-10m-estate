# Gulf Reinsurance Tariff

Every change to a gulf reinsurance tariff is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the gulf reinsurance tariff; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| reinsurance ref | str | 10 |
| expiry date | date | 8 |
| deductible amount | dec | 15 |
| created ts | ts | 26 |
| vessel name | str | 40 |
| peril code | code | 4 |
| gross amount | dec | 15 |
| broker ref | str | 14 |

Owner: Reinsurance team.
