# Levant2Reinsurance Insured

Every change to a levant2reinsurance insured is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the levant2reinsurance insured; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| reinsurance ref | str | 12 |
| rate pct | dec | 7 |
| port of discharge | str | 5 |
| cargo class | code | 4 |
| remarks | str | 120 |
| sum insured | dec | 15 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |

Owner: Underwriting team.
