# Baltic Inland Vessel

Underwriting authority limits apply to the baltic inland vessel; amounts above the limit go to a referral queue.
The nightly batch picks up open baltic inland vessel records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| inland ref | str | 16 |
| quantity | int | 9 |
| vessel name | str | 40 |
| approved flag | bool | 1 |
| created by | str | 12 |
| reserve amount | dec | 15 |
| broker ref | str | 14 |
| contact email | str | 80 |

Owner: Finance team.
