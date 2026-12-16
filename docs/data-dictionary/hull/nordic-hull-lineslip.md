# Nordic Hull Lineslip

The nightly batch picks up open nordic hull lineslip records and carries them into the bordereau extract.
Underwriting authority limits apply to the nordic hull lineslip; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| hull ref | str | 12 |
| treaty ref | str | 12 |
| cancelled flag | bool | 1 |
| effective date | date | 8 |
| gross amount | dec | 15 |
| sum insured | dec | 15 |
| container count | int | 5 |
| remarks | str | 120 |

Owner: Claims team.
