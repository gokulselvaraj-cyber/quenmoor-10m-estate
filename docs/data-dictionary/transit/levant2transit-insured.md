# Levant2Transit Insured

Every change to a levant2transit insured is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the levant2transit insured; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| transit ref | str | 12 |
| gross amount | dec | 15 |
| treaty ref | str | 12 |
| updated ts | ts | 26 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| country code | code | 2 |
| sum insured | dec | 15 |
| reserve amount | dec | 15 |
| effective date | date | 8 |
| cancelled flag | bool | 1 |

Owner: Operations team.
