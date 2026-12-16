# Amer Fleet Peril

Underwriting authority limits apply to the amer fleet peril; amounts above the limit go to a referral queue.
The nightly batch picks up open amer fleet peril records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| fleet ref | str | 10 |
| settlement date | date | 8 |
| line count | int | 5 |
| cargo class | code | 4 |
| quantity | int | 9 |
| net amount | dec | 15 |
| cancelled flag | bool | 1 |
| approved flag | bool | 1 |
| rate pct | dec | 7 |
| vessel name | str | 40 |

Owner: Operations team.
