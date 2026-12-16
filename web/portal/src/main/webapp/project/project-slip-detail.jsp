<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- project-slip-detail: project slip before it reaches the ledger --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Project Slip" />
</jsp:include>
<div class="qnm-page qnm-project-slip">
  <h1>Project Slip</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Slip no</th>
      <th>Project ref</th>
      <th>Currency code</th>
      <th>Net amount</th>
      <th>Container count</th>
      <th>Broker ref</th>
      <th>Gross weight kg</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${projectSlipList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.slipNo}" /></td>
          <td><c:out value="${row.projectRef}" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${projectSlip.settlementDate gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-slip.settlement-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(projectSlip.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:if test="${projectSlip.slipNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-slip.slip-no.notice" />
    </div>
  </c:if>
  <c:if test="${projectSlip.projectRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-slip.project-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(projectSlip.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:choose>
    <c:when test="${projectSlip.slipNo == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectSlip.slipNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectSlip.settlementDate gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-slip.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${projectSlip.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-slip.insured-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(projectSlip.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:if test="${projectSlip.grossWeightKg gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-slip.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${projectSlip.slipNo gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-slip.slip-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectSlip.slipNo == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectSlip.slipNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectSlip.ratePct gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-slip.rate-pct.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectSlip.slipNo == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectSlip.slipNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectSlip.ratePct == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectSlip.ratePct}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
