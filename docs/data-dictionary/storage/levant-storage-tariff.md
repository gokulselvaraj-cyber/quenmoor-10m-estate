# Levant Storage Tariff

Underwriting authority limits apply to the levant storage tariff; amounts above the limit go to a referral queue.
Every change to a levant storage tariff is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| storage ref | str | 16 |
| voyage ref | str | 16 |
| effective date | date | 8 |
| line count | int | 5 |
| peril code | code | 4 |
| port of discharge | str | 5 |
| quantity | int | 9 |
| priority | int | 3 |

Owner: Reinsurance team.
