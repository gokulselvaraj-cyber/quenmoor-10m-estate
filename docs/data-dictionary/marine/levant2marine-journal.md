# Levant2Marine Journal

The nightly batch picks up open levant2marine journal records and carries them into the bordereau extract.
Underwriting authority limits apply to the levant2marine journal; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| marine ref | str | 16 |
| effective date | date | 8 |
| net amount | dec | 15 |
| gross amount | dec | 15 |
| priority | int | 3 |
| treaty ref | str | 12 |
| cancelled flag | bool | 1 |
| contact email | str | 80 |
| reserve amount | dec | 15 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| remarks | str | 120 |
| expiry date | date | 8 |

Owner: Finance team.
