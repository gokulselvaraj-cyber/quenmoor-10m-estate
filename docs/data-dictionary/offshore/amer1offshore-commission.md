# Amer1Offshore Commission

The nightly batch picks up open amer1offshore commission records and carries them into the bordereau extract.
The amer1offshore commission is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| offshore ref | str | 16 |
| country code | code | 2 |
| expiry date | date | 8 |
| lien flag | bool | 1 |
| created by | str | 12 |
| rate pct | dec | 7 |
| vessel name | str | 40 |
| deductible amount | dec | 15 |
| effective date | date | 8 |
| treaty ref | str | 12 |

Owner: Underwriting team.
