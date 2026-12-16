# Levant2Cargo Bordereau

The nightly batch picks up open levant2cargo bordereau records and carries them into the bordereau extract.
Underwriting authority limits apply to the levant2cargo bordereau; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| cargo ref | str | 12 |
| cancelled flag | bool | 1 |
| vessel name | str | 40 |
| surveyor ref | str | 12 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |
| priority | int | 3 |
| port of discharge | str | 5 |
| gross amount | dec | 15 |
| sum insured | dec | 15 |
| net amount | dec | 15 |

Owner: Claims team.
