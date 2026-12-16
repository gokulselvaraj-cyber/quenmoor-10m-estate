# Emea Inland Slip

Underwriting authority limits apply to the emea inland slip; amounts above the limit go to a referral queue.
Underwriting authority limits apply to the emea inland slip; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| inland ref | str | 16 |
| settlement date | date | 8 |
| gross amount | dec | 15 |
| reserve amount | dec | 15 |
| lien flag | bool | 1 |
| container count | int | 5 |
| effective date | date | 8 |
| updated ts | ts | 26 |
| approved flag | bool | 1 |
| cargo class | code | 4 |
| port of loading | str | 5 |

Owner: Underwriting team.
