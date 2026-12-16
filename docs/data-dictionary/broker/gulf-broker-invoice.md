# Gulf Broker Invoice

The nightly batch picks up open gulf broker invoice records and carries them into the bordereau extract.
Underwriting authority limits apply to the gulf broker invoice; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| broker ref | str | 12 |
| contact email | str | 80 |
| country code | code | 2 |
| rate pct | dec | 7 |
| quantity | int | 9 |
| gross weight kg | dec | 11 |
| approved flag | bool | 1 |
| created ts | ts | 26 |
| remarks | str | 120 |
| tax amount | dec | 13 |
| port of loading | str | 5 |

Owner: Finance team.
