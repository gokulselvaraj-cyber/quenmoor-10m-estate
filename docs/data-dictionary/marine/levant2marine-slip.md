# Levant2Marine Slip

Underwriting authority limits apply to the levant2marine slip; amounts above the limit go to a referral queue.
Every change to a levant2marine slip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| marine ref | str | 12 |
| priority | int | 3 |
| gross weight kg | dec | 11 |
| status code | code | 3 |
| approved flag | bool | 1 |
| sum insured | dec | 15 |
| cargo class | code | 4 |
| lien flag | bool | 1 |
| gross amount | dec | 15 |

Owner: Claims team.
