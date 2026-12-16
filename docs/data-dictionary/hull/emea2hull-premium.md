# Emea2Hull Premium

The emea2hull premium is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the emea2hull premium; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| hull ref | str | 10 |
| effective date | date | 8 |
| contact email | str | 80 |
| approved flag | bool | 1 |
| container count | int | 5 |
| gross weight kg | dec | 11 |
| currency code | code | 3 |
| port of loading | str | 5 |

Owner: Underwriting team.
