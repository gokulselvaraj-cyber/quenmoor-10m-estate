<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-port-detail: marine port before it reaches the ledger --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Marine Port" />
</jsp:include>
<div class="qnm-page qnm-marine-port">
  <h1>Marine Port</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Port no</th>
      <th>Marine ref</th>
      <th>Treaty ref</th>
      <th>Priority</th>
      <th>Container count</th>
      <th>Insured name</th>
      <th>Effective date</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${marinePortList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.portNo}" /></td>
          <td><c:out value="${row.marineRef}" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(marinePort.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${marinePort.containerCount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-port.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${marinePort.grossWeightKg gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-port.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${marinePort.priority gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-port.priority.notice" />
    </div>
  </c:if>
  <c:if test="${marinePort.marineRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-port.marine-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portNo">Port no</label>
    <input type="text" id="portNo" name="portNo" value="${fn:escapeXml(marinePort.portNo)}" />
    <span class="hint"><fmt:message key="hint.port-no" /></span>
  </div>
  <c:choose>
    <c:when test="${marinePort.grossAmount == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marinePort.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marinePort.marineRef == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marinePort.marineRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marinePort.portNo gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-port.port-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(marinePort.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:choose>
    <c:when test="${marinePort.netAmount == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marinePort.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(marinePort.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:if test="${marinePort.effectiveDate gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-port.effective-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marinePort.effectiveDate == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marinePort.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marinePort.portNo == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marinePort.portNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marinePort.grossAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-port.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${marinePort.cancelledFlag gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-port.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:if test="${marinePort.insuredName gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-port.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${marinePort.containerCount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-port.container-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marinePort.portOfDischarge == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marinePort.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marinePort.effectiveDate gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-port.effective-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(marinePort.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(marinePort.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(marinePort.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:if test="${marinePort.insuredName gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-port.insured-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marinePort.portOfDischarge == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marinePort.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="portNo">Port no</label>
    <input type="text" id="portNo" name="portNo" value="${fn:escapeXml(marinePort.portNo)}" />
    <span class="hint"><fmt:message key="hint.port-no" /></span>
  </div>
  <c:if test="${marinePort.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-port.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${marinePort.treatyRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-port.treaty-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(marinePort.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(marinePort.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(marinePort.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:if test="${marinePort.insuredName gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-port.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${marinePort.netAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-port.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${marinePort.cancelledFlag gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-port.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:if test="${marinePort.portNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-port.port-no.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
