<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- fleet-journal-search: fleet journal for sanction screening --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Fleet Journal" />
</jsp:include>
<div class="qnm-page qnm-fleet-journal">
  <h1>Fleet Journal</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Journal no</th>
      <th>Fleet ref</th>
      <th>Created by</th>
      <th>Approved flag</th>
      <th>Effective date</th>
      <th>Vessel name</th>
      <th>Port of discharge</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${fleetJournalList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.journalNo}" /></td>
          <td><c:out value="${row.fleetRef}" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${fleetJournal.portOfDischarge == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetJournal.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetJournal.treatyRef == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetJournal.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetJournal.createdBy gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-journal.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${fleetJournal.treatyRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-journal.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${fleetJournal.createdBy gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-journal.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${fleetJournal.treatyRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-journal.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${fleetJournal.vesselName gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-journal.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${fleetJournal.fleetRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-journal.fleet-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetJournal.fleetRef == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetJournal.fleetRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetJournal.effectiveDate == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetJournal.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetJournal.journalNo == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetJournal.journalNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetJournal.updatedTs gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-journal.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${fleetJournal.fleetRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-journal.fleet-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetJournal.approvedFlag == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetJournal.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetJournal.vesselName == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetJournal.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetJournal.portOfDischarge == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetJournal.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetJournal.updatedTs gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-journal.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${fleetJournal.createdBy gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-journal.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${fleetJournal.effectiveDate gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-journal.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${fleetJournal.createdBy gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-journal.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${fleetJournal.updatedTs gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-journal.updated-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(fleetJournal.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(fleetJournal.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(fleetJournal.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:if test="${fleetJournal.updatedTs gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-journal.updated-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetJournal.insuredName == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetJournal.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetJournal.journalNo == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetJournal.journalNo}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
