# Apac Project Treaty

The apac project treaty is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open apac project treaty records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| project ref | str | 16 |
| currency code | code | 3 |
| peril code | code | 4 |
| tax amount | dec | 13 |
| broker ref | str | 14 |
| country code | code | 2 |
| sum insured | dec | 15 |
| treaty ref | str | 12 |
| expiry date | date | 8 |
| cancelled flag | bool | 1 |
| effective date | date | 8 |
| lien flag | bool | 1 |

Owner: Operations team.
