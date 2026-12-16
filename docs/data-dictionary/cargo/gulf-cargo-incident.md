# Gulf Cargo Incident

The nightly batch picks up open gulf cargo incident records and carries them into the bordereau extract.
Underwriting authority limits apply to the gulf cargo incident; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| cargo ref | str | 12 |
| net amount | dec | 15 |
| remarks | str | 120 |
| treaty ref | str | 12 |
| priority | int | 3 |
| contact email | str | 80 |
| reserve amount | dec | 15 |
| lien flag | bool | 1 |
| country code | code | 2 |
| container count | int | 5 |

Owner: Underwriting team.
