# Amer Storage Limit

Underwriting authority limits apply to the amer storage limit; amounts above the limit go to a referral queue.
Every change to a amer storage limit is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| storage ref | str | 10 |
| gross weight kg | dec | 11 |
| port of loading | str | 5 |
| expiry date | date | 8 |
| effective date | date | 8 |
| settlement date | date | 8 |
| peril code | code | 4 |
| container count | int | 5 |
| gross amount | dec | 15 |
| contact email | str | 80 |

Owner: Reinsurance team.
