# Baltic Transit Reserve

The nightly batch picks up open baltic transit reserve records and carries them into the bordereau extract.
Underwriting authority limits apply to the baltic transit reserve; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| transit ref | str | 16 |
| priority | int | 3 |
| sum insured | dec | 15 |
| status code | code | 3 |
| broker ref | str | 14 |
| rate pct | dec | 7 |
| remarks | str | 120 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |

Owner: Claims team.
