# Hull Carrier

The hull carrier is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the hull carrier; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| hull ref | str | 12 |
| created by | str | 12 |
| peril code | code | 4 |
| gross amount | dec | 15 |
| line count | int | 5 |
| treaty ref | str | 12 |
| cancelled flag | bool | 1 |
| insured name | str | 60 |
| expiry date | date | 8 |
| cargo class | code | 4 |
| lien flag | bool | 1 |
| effective date | date | 8 |

Owner: Underwriting team.
