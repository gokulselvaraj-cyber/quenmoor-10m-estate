# Baltic Inland Certificate

The baltic inland certificate is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open baltic inland certificate records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| inland ref | str | 16 |
| line count | int | 5 |
| approved flag | bool | 1 |
| country code | code | 2 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |
| sum insured | dec | 15 |
| port of discharge | str | 5 |

Owner: Reinsurance team.
