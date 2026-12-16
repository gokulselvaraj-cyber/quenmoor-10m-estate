      * ==================================================================
      * COPYBOOK : AUDI06GW - AMER1INLAND AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDI06GW.
           05  AUDI-REC-TYPE        PIC X(2).
           05  AUDI-AUDIT-NO              PIC X(12).
           05  AUDI-INLAND-REF            PIC X(12).
           05  AUDI-TREATY-REF            PIC X(12).
           05  AUDI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  AUDI-LINE-COUNT            PIC S9(9) COMP.
           05  AUDI-BROKER-REF            PIC X(14).
           05  AUDI-PERIL-CODE            PIC X(4).
           05  AUDI-STATUS-CODE           PIC X(3).
           05  AUDI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  AUDI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  AUDI-FILLER          PIC X(24).
