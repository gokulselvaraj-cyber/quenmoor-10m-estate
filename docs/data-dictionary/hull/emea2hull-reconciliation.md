# Emea2Hull Reconciliation

Underwriting authority limits apply to the emea2hull reconciliation; amounts above the limit go to a referral queue.
The nightly batch picks up open emea2hull reconciliation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| hull ref | str | 12 |
| status code | code | 3 |
| tax amount | dec | 13 |
| treaty ref | str | 12 |
| cancelled flag | bool | 1 |
| approved flag | bool | 1 |
| lien flag | bool | 1 |
| net amount | dec | 15 |
| gross amount | dec | 15 |
| container count | int | 5 |
| cargo class | code | 4 |
| port of loading | str | 5 |

Owner: Operations team.
