# Amer1Offshore Surveyor

The nightly batch picks up open amer1offshore surveyor records and carries them into the bordereau extract.
Underwriting authority limits apply to the amer1offshore surveyor; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| offshore ref | str | 10 |
| effective date | date | 8 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |
| cargo class | code | 4 |
| approved flag | bool | 1 |
| gross weight kg | dec | 11 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |

Owner: Reinsurance team.
