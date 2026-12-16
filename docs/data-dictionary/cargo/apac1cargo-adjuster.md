# Apac1Cargo Adjuster

Underwriting authority limits apply to the apac1cargo adjuster; amounts above the limit go to a referral queue.
The nightly batch picks up open apac1cargo adjuster records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| cargo ref | str | 16 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |
| broker ref | str | 14 |
| peril code | code | 4 |
| approved flag | bool | 1 |
| remarks | str | 120 |
| reserve amount | dec | 15 |

Owner: Operations team.
