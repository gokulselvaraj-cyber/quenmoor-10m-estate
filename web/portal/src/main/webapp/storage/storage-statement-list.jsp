<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- storage-statement-list: storage statement before it reaches the ledger --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Storage Statement" />
</jsp:include>
<div class="qnm-page qnm-storage-statement">
  <h1>Storage Statement</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Statement no</th>
      <th>Storage ref</th>
      <th>Updated ts</th>
      <th>Settlement date</th>
      <th>Sum insured</th>
      <th>Vessel name</th>
      <th>Insured name</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${storageStatementList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.statementNo}" /></td>
          <td><c:out value="${row.storageRef}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${storageStatement.settlementDate gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-statement.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${storageStatement.statementNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-statement.statement-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="storageRef">Storage ref</label>
    <input type="text" id="storageRef" name="storageRef" value="${fn:escapeXml(storageStatement.storageRef)}" />
    <span class="hint"><fmt:message key="hint.storage-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(storageStatement.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:choose>
    <c:when test="${storageStatement.updatedTs == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageStatement.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageStatement.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-statement.insured-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageStatement.vesselName == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageStatement.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageStatement.storageRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-statement.storage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(storageStatement.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:if test="${storageStatement.statementNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-statement.statement-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(storageStatement.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:if test="${storageStatement.vesselName gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-statement.vessel-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(storageStatement.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:choose>
    <c:when test="${storageStatement.storageRef == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageStatement.storageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageStatement.insuredName gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-statement.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${storageStatement.sumInsured gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-statement.sum-insured.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
