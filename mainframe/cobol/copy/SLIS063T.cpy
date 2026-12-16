      * ==================================================================
      * COPYBOOK : SLIS063T - APAC1STORAGE SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIS063T.
           05  SLIS-REC-TYPE        PIC X(2).
           05  SLIS-SLIP-NO               PIC X(12).
           05  SLIS-STORAGE-REF           PIC X(10).
           05  SLIS-VESSEL-NAME           PIC X(40).
           05  SLIS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SLIS-CREATED-BY            PIC X(12).
           05  SLIS-APPROVED-FLAG         PIC X.
           05  SLIS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SLIS-TREATY-REF            PIC X(12).
           05  SLIS-STATUS-CODE           PIC X(3).
           05  SLIS-FILLER          PIC X(33).
