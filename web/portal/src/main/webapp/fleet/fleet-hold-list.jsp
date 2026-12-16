<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- fleet-hold-list: fleet hold for the quarter-end accrual --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Fleet Hold" />
</jsp:include>
<div class="qnm-page qnm-fleet-hold">
  <h1>Fleet Hold</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Hold no</th>
      <th>Fleet ref</th>
      <th>Tax amount</th>
      <th>Lien flag</th>
      <th>Cargo class</th>
      <th>Treaty ref</th>
      <th>Line count</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${fleetHoldList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.holdNo}" /></td>
          <td><c:out value="${row.fleetRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${fleetHold.priority gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-hold.priority.notice" />
    </div>
  </c:if>
  <c:if test="${fleetHold.contactEmail gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-hold.contact-email.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(fleetHold.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetHold.insuredName == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetHold.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetHold.fleetRef == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetHold.fleetRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(fleetHold.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:if test="${fleetHold.portOfDischarge gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-hold.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetHold.lineCount == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetHold.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetHold.createdBy gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-hold.created-by.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(fleetHold.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetHold.createdBy == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetHold.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetHold.treatyRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-hold.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${fleetHold.portOfDischarge gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-hold.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${fleetHold.lineCount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-hold.line-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(fleetHold.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(fleetHold.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetHold.portOfDischarge == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetHold.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetHold.holdNo gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-hold.hold-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetHold.priority == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetHold.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetHold.contactEmail == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetHold.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(fleetHold.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetHold.portOfDischarge == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetHold.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(fleetHold.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:if test="${fleetHold.surveyorRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-hold.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetHold.lienFlag == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetHold.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetHold.fleetRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-hold.fleet-ref.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
