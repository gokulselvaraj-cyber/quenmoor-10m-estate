      * ==================================================================
      * COPYBOOK : QUOF071E - NORDIC1FLEET QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOF071E.
           05  QUOF-REC-TYPE        PIC X(2).
           05  QUOF-QUOTE-NO              PIC X(12).
           05  QUOF-FLEET-REF             PIC X(12).
           05  QUOF-LINE-COUNT            PIC S9(9) COMP.
           05  QUOF-PORT-OF-DISCHARGE     PIC X(5).
           05  QUOF-CONTACT-EMAIL         PIC X(80).
           05  QUOF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  QUOF-CREATED-TS            PIC X(26).
           05  QUOF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  QUOF-TREATY-REF            PIC X(12).
           05  QUOF-FILLER          PIC X(18).
