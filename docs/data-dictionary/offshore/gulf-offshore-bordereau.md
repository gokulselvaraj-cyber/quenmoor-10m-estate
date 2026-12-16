# Gulf Offshore Bordereau

The gulf offshore bordereau is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the gulf offshore bordereau; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| offshore ref | str | 12 |
| sum insured | dec | 15 |
| broker ref | str | 14 |
| line count | int | 5 |
| insured name | str | 60 |
| created by | str | 12 |
| net amount | dec | 15 |
| tax amount | dec | 13 |
| country code | code | 2 |
| gross weight kg | dec | 11 |
| lien flag | bool | 1 |
| cargo class | code | 4 |

Owner: Underwriting team.
