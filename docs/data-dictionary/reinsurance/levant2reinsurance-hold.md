# Levant2Reinsurance Hold

The nightly batch picks up open levant2reinsurance hold records and carries them into the bordereau extract.
Underwriting authority limits apply to the levant2reinsurance hold; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| reinsurance ref | str | 16 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |
| sum insured | dec | 15 |
| priority | int | 3 |
| voyage ref | str | 16 |
| cargo class | code | 4 |
| line count | int | 5 |
| status code | code | 3 |
| cancelled flag | bool | 1 |
| remarks | str | 120 |

Owner: Reinsurance team.
