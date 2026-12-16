<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-liability-condition-list: emea liability condition before it reaches the ledger --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Liability Condition" />
</jsp:include>
<div class="qnm-page qnm-emea-liability-condition">
  <h1>Emea Liability Condition</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Condition no</th>
      <th>Liability ref</th>
      <th>Created ts</th>
      <th>Country code</th>
      <th>Reserve amount</th>
      <th>Approved flag</th>
      <th>Treaty ref</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaLiabilityConditionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.conditionNo}" /></td>
          <td><c:out value="${row.liabilityRef}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${emeaLiabilityCondition.lineCount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-liability-condition.line-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(emeaLiabilityCondition.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(emeaLiabilityCondition.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(emeaLiabilityCondition.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:if test="${emeaLiabilityCondition.createdTs gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-liability-condition.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(emeaLiabilityCondition.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:if test="${emeaLiabilityCondition.createdTs gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-liability-condition.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${emeaLiabilityCondition.conditionNo gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-liability-condition.condition-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaLiabilityCondition.treatyRef == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaLiabilityCondition.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaLiabilityCondition.netAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-liability-condition.net-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaLiabilityCondition.deductibleAmount == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaLiabilityCondition.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
