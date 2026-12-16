# Gulf1Transit Treaty

The gulf1transit treaty is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open gulf1transit treaty records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| transit ref | str | 12 |
| treaty ref | str | 12 |
| remarks | str | 120 |
| rate pct | dec | 7 |
| vessel name | str | 40 |
| sum insured | dec | 15 |
| insured name | str | 60 |
| reserve amount | dec | 15 |

Owner: Operations team.
