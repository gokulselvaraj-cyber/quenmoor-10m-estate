# Amer Liability Renewal

Finance reconciles the amer liability renewal totals against the ledger at the end of each period.
The nightly batch picks up open amer liability renewal records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| liability ref | str | 10 |
| gross amount | dec | 15 |
| created by | str | 12 |
| country code | code | 2 |
| treaty ref | str | 12 |
| surveyor ref | str | 12 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |
| sum insured | dec | 15 |
| broker ref | str | 14 |

Owner: Operations team.
