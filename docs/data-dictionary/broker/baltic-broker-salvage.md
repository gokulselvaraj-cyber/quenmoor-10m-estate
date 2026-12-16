# Baltic Broker Salvage

Underwriting authority limits apply to the baltic broker salvage; amounts above the limit go to a referral queue.
The nightly batch picks up open baltic broker salvage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| broker ref | str | 12 |
| effective date | date | 8 |
| port of loading | str | 5 |
| approved flag | bool | 1 |
| sum insured | dec | 15 |
| vessel name | str | 40 |
| remarks | str | 120 |
| net amount | dec | 15 |
| rate pct | dec | 7 |
| port of discharge | str | 5 |
| peril code | code | 4 |

Owner: Finance team.
