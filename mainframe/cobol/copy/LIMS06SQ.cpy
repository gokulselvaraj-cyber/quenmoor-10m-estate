      * ==================================================================
      * COPYBOOK : LIMS06SQ - NORDIC1STORAGE LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMS06SQ.
           05  LIMS-REC-TYPE        PIC X(2).
           05  LIMS-LIMIT-NO              PIC X(12).
           05  LIMS-STORAGE-REF           PIC X(10).
           05  LIMS-BROKER-REF            PIC X(14).
           05  LIMS-TREATY-REF            PIC X(12).
           05  LIMS-SURVEYOR-REF          PIC X(12).
           05  LIMS-CREATED-TS            PIC X(26).
           05  LIMS-VESSEL-NAME           PIC X(40).
           05  LIMS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LIMS-VOYAGE-REF            PIC X(16).
           05  LIMS-FILLER          PIC X(18).
