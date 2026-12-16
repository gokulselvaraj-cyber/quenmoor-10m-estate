# Levant Hull Inspection

The nightly batch picks up open levant hull inspection records and carries them into the bordereau extract.
Underwriting authority limits apply to the levant hull inspection; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| hull ref | str | 16 |
| effective date | date | 8 |
| cargo class | code | 4 |
| surveyor ref | str | 12 |
| gross weight kg | dec | 11 |
| remarks | str | 120 |
| sum insured | dec | 15 |
| vessel name | str | 40 |
| status code | code | 3 |
| broker ref | str | 14 |
| gross amount | dec | 15 |

Owner: Finance team.
