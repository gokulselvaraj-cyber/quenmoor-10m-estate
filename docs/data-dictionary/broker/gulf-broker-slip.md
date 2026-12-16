# Gulf Broker Slip

Underwriting authority limits apply to the gulf broker slip; amounts above the limit go to a referral queue.
The nightly batch picks up open gulf broker slip records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| broker ref | str | 10 |
| expiry date | date | 8 |
| lien flag | bool | 1 |
| created by | str | 12 |
| contact email | str | 80 |
| created ts | ts | 26 |
| net amount | dec | 15 |
| rate pct | dec | 7 |
| surveyor ref | str | 12 |
| treaty ref | str | 12 |
| country code | code | 2 |
| remarks | str | 120 |
| reserve amount | dec | 15 |

Owner: Finance team.
