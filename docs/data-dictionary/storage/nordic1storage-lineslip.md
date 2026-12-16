# Nordic1Storage Lineslip

The nightly batch picks up open nordic1storage lineslip records and carries them into the bordereau extract.
The nordic1storage lineslip is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| storage ref | str | 16 |
| container count | int | 5 |
| country code | code | 2 |
| effective date | date | 8 |
| currency code | code | 3 |
| created by | str | 12 |
| sum insured | dec | 15 |
| priority | int | 3 |
| gross weight kg | dec | 11 |
| created ts | ts | 26 |

Owner: Claims team.
