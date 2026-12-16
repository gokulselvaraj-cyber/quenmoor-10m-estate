# Emea2Transit Insured

Underwriting authority limits apply to the emea2transit insured; amounts above the limit go to a referral queue.
Every change to a emea2transit insured is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| transit ref | str | 10 |
| approved flag | bool | 1 |
| priority | int | 3 |
| gross weight kg | dec | 11 |
| cargo class | code | 4 |
| sum insured | dec | 15 |
| lien flag | bool | 1 |
| port of loading | str | 5 |

Owner: Claims team.
