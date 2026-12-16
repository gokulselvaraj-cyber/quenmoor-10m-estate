# Amer1Storage Endorsement

The nightly batch picks up open amer1storage endorsement records and carries them into the bordereau extract.
Underwriting authority limits apply to the amer1storage endorsement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| storage ref | str | 12 |
| gross weight kg | dec | 11 |
| contact email | str | 80 |
| line count | int | 5 |
| treaty ref | str | 12 |
| gross amount | dec | 15 |
| peril code | code | 4 |
| port of loading | str | 5 |
| net amount | dec | 15 |
| container count | int | 5 |
| cancelled flag | bool | 1 |

Owner: Reinsurance team.
