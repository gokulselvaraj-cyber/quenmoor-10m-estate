<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- liability-condition-edit: liability condition after the broker amends the slip --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Liability Condition" />
</jsp:include>
<div class="qnm-page qnm-liability-condition">
  <h1>Liability Condition</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Condition no</th>
      <th>Liability ref</th>
      <th>Broker ref</th>
      <th>Approved flag</th>
      <th>Created ts</th>
      <th>Priority</th>
      <th>Rate pct</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${liabilityConditionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.conditionNo}" /></td>
          <td><c:out value="${row.liabilityRef}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${liabilityCondition.approvedFlag == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityCondition.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="conditionNo">Condition no</label>
    <input type="text" id="conditionNo" name="conditionNo" value="${fn:escapeXml(liabilityCondition.conditionNo)}" />
    <span class="hint"><fmt:message key="hint.condition-no" /></span>
  </div>
  <c:if test="${liabilityCondition.approvedFlag gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-condition.approved-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="liabilityRef">Liability ref</label>
    <input type="text" id="liabilityRef" name="liabilityRef" value="${fn:escapeXml(liabilityCondition.liabilityRef)}" />
    <span class="hint"><fmt:message key="hint.liability-ref" /></span>
  </div>
  <c:if test="${liabilityCondition.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-condition.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityCondition.expiryDate gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-condition.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityCondition.ratePct gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-condition.rate-pct.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityCondition.liabilityRef == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityCondition.liabilityRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityCondition.brokerRef == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityCondition.brokerRef}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
