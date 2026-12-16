# Emea2Offshore Inspection

The nightly batch picks up open emea2offshore inspection records and carries them into the bordereau extract.
The emea2offshore inspection is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| offshore ref | str | 12 |
| cancelled flag | bool | 1 |
| lien flag | bool | 1 |
| line count | int | 5 |
| surveyor ref | str | 12 |
| approved flag | bool | 1 |
| deductible amount | dec | 15 |
| quantity | int | 9 |
| gross amount | dec | 15 |
| broker ref | str | 14 |
| cargo class | code | 4 |
| rate pct | dec | 7 |
| updated ts | ts | 26 |

Owner: Reinsurance team.
