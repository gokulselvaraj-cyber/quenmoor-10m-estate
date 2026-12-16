      * ==================================================================
      * COPYBOOK : JOUO04VQ - LEVANT OFFSHORE JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUO04VQ.
           05  JOUO-REC-TYPE        PIC X(2).
           05  JOUO-JOURNAL-NO            PIC X(12).
           05  JOUO-OFFSHORE-REF          PIC X(16).
           05  JOUO-LINE-COUNT            PIC S9(9) COMP.
           05  JOUO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  JOUO-UPDATED-TS            PIC X(26).
           05  JOUO-STATUS-CODE           PIC X(3).
           05  JOUO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  JOUO-PRIORITY              PIC S9(9) COMP.
           05  JOUO-BROKER-REF            PIC X(14).
           05  JOUO-FILLER          PIC X(30).
