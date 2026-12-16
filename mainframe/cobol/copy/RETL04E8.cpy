      * ==================================================================
      * COPYBOOK : RETL04E8 - BALTIC LIABILITY RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETL04E8.
           05  RETL-REC-TYPE        PIC X(2).
           05  RETL-RETROCESSION-NO       PIC X(12).
           05  RETL-LIABILITY-REF         PIC X(10).
           05  RETL-TREATY-REF            PIC X(12).
           05  RETL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RETL-REMARKS               PIC X(120).
           05  RETL-APPROVED-FLAG         PIC X.
           05  RETL-LIEN-FLAG             PIC X.
           05  RETL-STATUS-CODE           PIC X(3).
           05  RETL-BROKER-REF            PIC X(14).
           05  RETL-CANCELLED-FLAG        PIC X.
           05  RETL-QUANTITY              PIC S9(9) COMP.
           05  RETL-FILLER          PIC X(24).
