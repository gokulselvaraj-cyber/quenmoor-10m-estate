<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- fleet-clause-list: fleet clause for the nightly close --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Fleet Clause" />
</jsp:include>
<div class="qnm-page qnm-fleet-clause">
  <h1>Fleet Clause</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Clause no</th>
      <th>Fleet ref</th>
      <th>Currency code</th>
      <th>Insured name</th>
      <th>Quantity</th>
      <th>Vessel name</th>
      <th>Cancelled flag</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${fleetClauseList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.clauseNo}" /></td>
          <td><c:out value="${row.fleetRef}" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${fleetClause.quantity gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-clause.quantity.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(fleetClause.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:if test="${fleetClause.quantity gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-clause.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetClause.createdTs == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetClause.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(fleetClause.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:if test="${fleetClause.cancelledFlag gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-clause.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:if test="${fleetClause.insuredName gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-clause.insured-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetClause.fleetRef == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetClause.fleetRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetClause.quantity gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-clause.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${fleetClause.vesselName gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-clause.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${fleetClause.createdTs gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-clause.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${fleetClause.createdTs gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-clause.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${fleetClause.lineCount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-clause.line-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(fleetClause.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:if test="${fleetClause.approvedFlag gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-clause.approved-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetClause.currencyCode == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetClause.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(fleetClause.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:if test="${fleetClause.quantity gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-clause.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetClause.quantity == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetClause.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetClause.clauseNo == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetClause.clauseNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetClause.statusCode == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetClause.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetClause.quantity gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-clause.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetClause.containerCount == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetClause.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetClause.vesselName gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-clause.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${fleetClause.createdTs gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-clause.created-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetClause.cancelledFlag == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetClause.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(fleetClause.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(fleetClause.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:if test="${fleetClause.quantity gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-clause.quantity.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(fleetClause.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
