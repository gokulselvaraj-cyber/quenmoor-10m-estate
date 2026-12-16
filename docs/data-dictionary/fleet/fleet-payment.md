# Fleet Payment

Underwriting authority limits apply to the fleet payment; amounts above the limit go to a referral queue.
The nightly batch picks up open fleet payment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| fleet ref | str | 10 |
| lien flag | bool | 1 |
| line count | int | 5 |
| peril code | code | 4 |
| treaty ref | str | 12 |
| gross amount | dec | 15 |
| container count | int | 5 |
| approved flag | bool | 1 |
| effective date | date | 8 |
| cancelled flag | bool | 1 |
| cargo class | code | 4 |

Owner: Underwriting team.
