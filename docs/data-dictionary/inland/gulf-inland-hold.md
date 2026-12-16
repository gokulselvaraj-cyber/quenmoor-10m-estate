# Gulf Inland Hold

The nightly batch picks up open gulf inland hold records and carries them into the bordereau extract.
The gulf inland hold is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| inland ref | str | 10 |
| remarks | str | 120 |
| status code | code | 3 |
| surveyor ref | str | 12 |
| voyage ref | str | 16 |
| cargo class | code | 4 |
| contact email | str | 80 |
| broker ref | str | 14 |

Owner: Claims team.
