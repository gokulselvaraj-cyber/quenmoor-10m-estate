<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-port-search: marine port for sanction screening --%>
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
  <c:choose>
    <c:when test="${marinePort.treatyRef == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marinePort.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marinePort.treatyRef == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marinePort.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marinePort.netAmount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-port.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${marinePort.treatyRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-port.treaty-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marinePort.effectiveDate == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marinePort.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marinePort.portOfDischarge == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marinePort.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marinePort.priority gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-port.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(marinePort.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <c:if test="${marinePort.netAmount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-port.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${marinePort.grossAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-port.gross-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(marinePort.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:if test="${marinePort.netAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-port.net-amount.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
