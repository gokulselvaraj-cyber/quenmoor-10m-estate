# Amer Hull Manifest

Every change to a amer hull manifest is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the amer hull manifest; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| hull ref | str | 16 |
| created by | str | 12 |
| remarks | str | 120 |
| sum insured | dec | 15 |
| cargo class | code | 4 |
| expiry date | date | 8 |
| peril code | code | 4 |
| approved flag | bool | 1 |

Owner: Claims team.
