# Nordic1Marine Retrocession

The nightly batch picks up open nordic1marine retrocession records and carries them into the bordereau extract.
Underwriting authority limits apply to the nordic1marine retrocession; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| marine ref | str | 12 |
| broker ref | str | 14 |
| country code | code | 2 |
| port of discharge | str | 5 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |
| status code | code | 3 |

Owner: Claims team.
