# Nordic Transit Recovery

The nightly batch picks up open nordic transit recovery records and carries them into the bordereau extract.
The nordic transit recovery is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| transit ref | str | 16 |
| contact email | str | 80 |
| surveyor ref | str | 12 |
| net amount | dec | 15 |
| sum insured | dec | 15 |
| container count | int | 5 |
| broker ref | str | 14 |
| vessel name | str | 40 |
| country code | code | 2 |

Owner: Operations team.
