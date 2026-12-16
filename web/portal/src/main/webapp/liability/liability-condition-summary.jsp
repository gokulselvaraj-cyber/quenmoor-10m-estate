<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- liability-condition-summary: liability condition before it reaches the ledger --%>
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
  <c:if test="${liabilityCondition.createdTs gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-condition.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityCondition.liabilityRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-condition.liability-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(liabilityCondition.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(liabilityCondition.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityCondition.expiryDate == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityCondition.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityCondition.ratePct gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-condition.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityCondition.approvedFlag gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-condition.approved-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(liabilityCondition.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityCondition.contactEmail == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityCondition.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityCondition.conditionNo gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-condition.condition-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityCondition.contactEmail == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityCondition.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityCondition.insuredName gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-condition.insured-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityCondition.approvedFlag == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityCondition.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityCondition.ratePct gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-condition.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityCondition.conditionNo gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-condition.condition-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityCondition.brokerRef == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityCondition.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityCondition.expiryDate gt 0}">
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
    <c:when test="${liabilityCondition.ratePct == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityCondition.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityCondition.brokerRef == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityCondition.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(liabilityCondition.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(liabilityCondition.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(liabilityCondition.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityCondition.conditionNo == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityCondition.conditionNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityCondition.insuredName == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityCondition.insuredName}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
