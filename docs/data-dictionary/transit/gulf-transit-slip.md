# Gulf Transit Slip

Finance reconciles the gulf transit slip totals against the ledger at the end of each period.
The nightly batch picks up open gulf transit slip records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| transit ref | str | 12 |
| currency code | code | 3 |
| expiry date | date | 8 |
| country code | code | 2 |
| broker ref | str | 14 |
| approved flag | bool | 1 |
| created ts | ts | 26 |
| reserve amount | dec | 15 |
| tax amount | dec | 13 |
| sum insured | dec | 15 |
| contact email | str | 80 |

Owner: Claims team.
