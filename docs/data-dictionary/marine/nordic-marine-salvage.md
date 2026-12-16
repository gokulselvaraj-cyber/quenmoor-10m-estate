# Nordic Marine Salvage

The nightly batch picks up open nordic marine salvage records and carries them into the bordereau extract.
Underwriting authority limits apply to the nordic marine salvage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| marine ref | str | 16 |
| net amount | dec | 15 |
| effective date | date | 8 |
| cargo class | code | 4 |
| port of discharge | str | 5 |
| created by | str | 12 |
| peril code | code | 4 |
| cancelled flag | bool | 1 |
| settlement date | date | 8 |
| expiry date | date | 8 |
| quantity | int | 9 |
| sum insured | dec | 15 |

Owner: Operations team.
