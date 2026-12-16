# Iberia1Cargo Claim

The nightly batch picks up open iberia1cargo claim records and carries them into the bordereau extract.
Underwriting authority limits apply to the iberia1cargo claim; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| cargo ref | str | 12 |
| reserve amount | dec | 15 |
| rate pct | dec | 7 |
| cargo class | code | 4 |
| treaty ref | str | 12 |
| created by | str | 12 |
| net amount | dec | 15 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |
| vessel name | str | 40 |
| remarks | str | 120 |
| country code | code | 2 |

Owner: Underwriting team.
