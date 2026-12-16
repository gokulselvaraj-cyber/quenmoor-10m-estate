# Apac Reinsurance Salvage

The apac reinsurance salvage is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open apac reinsurance salvage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| reinsurance ref | str | 10 |
| cancelled flag | bool | 1 |
| status code | code | 3 |
| net amount | dec | 15 |
| remarks | str | 120 |
| approved flag | bool | 1 |
| sum insured | dec | 15 |
| port of discharge | str | 5 |
| gross weight kg | dec | 11 |
| cargo class | code | 4 |
| lien flag | bool | 1 |

Owner: Underwriting team.
