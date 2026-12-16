      * ==================================================================
      * COPYBOOK : JOUI00ME - EMEA INLAND JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUI00ME.
           05  JOUI-REC-TYPE        PIC X(2).
           05  JOUI-JOURNAL-NO            PIC X(12).
           05  JOUI-INLAND-REF            PIC X(12).
           05  JOUI-PRIORITY              PIC S9(9) COMP.
           05  JOUI-CURRENCY-CODE         PIC X(3).
           05  JOUI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  JOUI-BROKER-REF            PIC X(14).
           05  JOUI-LINE-COUNT            PIC S9(9) COMP.
           05  JOUI-PORT-OF-LOADING       PIC X(5).
           05  JOUI-COUNTRY-CODE          PIC X(2).
           05  JOUI-REMARKS               PIC X(120).
           05  JOUI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  JOUI-APPROVED-FLAG         PIC X.
           05  JOUI-FILLER          PIC X(30).
