      * ==================================================================
      * COPYBOOK : LIMI02B2 - NORDIC INLAND LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMI02B2.
           05  LIMI-REC-TYPE        PIC X(2).
           05  LIMI-LIMIT-NO              PIC X(12).
           05  LIMI-INLAND-REF            PIC X(16).
           05  LIMI-CURRENCY-CODE         PIC X(3).
           05  LIMI-STATUS-CODE           PIC X(3).
           05  LIMI-VOYAGE-REF            PIC X(16).
           05  LIMI-APPROVED-FLAG         PIC X.
           05  LIMI-LINE-COUNT            PIC S9(9) COMP.
           05  LIMI-PORT-OF-LOADING       PIC X(5).
           05  LIMI-PORT-OF-DISCHARGE     PIC X(5).
           05  LIMI-CREATED-TS            PIC X(26).
           05  LIMI-PRIORITY              PIC S9(9) COMP.
           05  LIMI-TREATY-REF            PIC X(12).
           05  LIMI-UPDATED-TS            PIC X(26).
           05  LIMI-BROKER-REF            PIC X(14).
           05  LIMI-FILLER          PIC X(30).
