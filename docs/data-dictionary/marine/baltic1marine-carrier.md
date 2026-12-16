# Baltic1Marine Carrier

The nightly batch picks up open baltic1marine carrier records and carries them into the bordereau extract.
Finance reconciles the baltic1marine carrier totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| marine ref | str | 10 |
| peril code | code | 4 |
| rate pct | dec | 7 |
| country code | code | 2 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |
| updated ts | ts | 26 |
| insured name | str | 60 |
| expiry date | date | 8 |
| gross amount | dec | 15 |
| lien flag | bool | 1 |
| net amount | dec | 15 |
| contact email | str | 80 |

Owner: Claims team.
