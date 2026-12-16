      * ==================================================================
      * COPYBOOK : TRER0508 - EMEA1REINSURANCE TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TRER0508.
           05  TRER-REC-TYPE        PIC X(2).
           05  TRER-TREATY-NO             PIC X(12).
           05  TRER-REINSURANCE-REF       PIC X(10).
           05  TRER-CREATED-BY            PIC X(12).
           05  TRER-STATUS-CODE           PIC X(3).
           05  TRER-SURVEYOR-REF          PIC X(12).
           05  TRER-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  TRER-TREATY-REF            PIC X(12).
           05  TRER-VOYAGE-REF            PIC X(16).
           05  TRER-PERIL-CODE            PIC X(4).
           05  TRER-FILLER          PIC X(24).
