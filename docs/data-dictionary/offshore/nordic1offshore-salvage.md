# Nordic1Offshore Salvage

The nightly batch picks up open nordic1offshore salvage records and carries them into the bordereau extract.
Underwriting authority limits apply to the nordic1offshore salvage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| offshore ref | str | 10 |
| line count | int | 5 |
| port of loading | str | 5 |
| cargo class | code | 4 |
| broker ref | str | 14 |
| rate pct | dec | 7 |
| expiry date | date | 8 |
| approved flag | bool | 1 |
| gross weight kg | dec | 11 |
| port of discharge | str | 5 |
| surveyor ref | str | 12 |
| peril code | code | 4 |
| tax amount | dec | 13 |

Owner: Underwriting team.
