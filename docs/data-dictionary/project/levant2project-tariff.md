# Levant2Project Tariff

Every change to a levant2project tariff is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the levant2project tariff; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| project ref | str | 12 |
| surveyor ref | str | 12 |
| created ts | ts | 26 |
| expiry date | date | 8 |
| effective date | date | 8 |
| port of loading | str | 5 |
| reserve amount | dec | 15 |
| country code | code | 2 |

Owner: Claims team.
