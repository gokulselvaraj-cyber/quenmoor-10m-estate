# Amer Fleet Certificate

The amer fleet certificate is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open amer fleet certificate records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| fleet ref | str | 10 |
| created by | str | 12 |
| tax amount | dec | 13 |
| broker ref | str | 14 |
| cancelled flag | bool | 1 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| currency code | code | 3 |
| created ts | ts | 26 |
| gross amount | dec | 15 |
| surveyor ref | str | 12 |

Owner: Reinsurance team.
