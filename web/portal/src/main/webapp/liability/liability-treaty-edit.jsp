<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- liability-treaty-edit: liability treaty once the treaty year rolls over --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Liability Treaty" />
</jsp:include>
<div class="qnm-page qnm-liability-treaty">
  <h1>Liability Treaty</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Treaty no</th>
      <th>Liability ref</th>
      <th>Surveyor ref</th>
      <th>Quantity</th>
      <th>Created by</th>
      <th>Rate pct</th>
      <th>Port of loading</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${liabilityTreatyList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.treatyNo}" /></td>
          <td><c:out value="${row.liabilityRef}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${liabilityTreaty.quantity gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-treaty.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityTreaty.contactEmail == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityTreaty.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityTreaty.liabilityRef == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityTreaty.liabilityRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(liabilityTreaty.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityTreaty.settlementDate == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityTreaty.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityTreaty.taxAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-treaty.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityTreaty.ratePct gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-treaty.rate-pct.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityTreaty.effectiveDate == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityTreaty.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityTreaty.portOfLoading gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-treaty.port-of-loading.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityTreaty.surveyorRef == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityTreaty.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(liabilityTreaty.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:if test="${liabilityTreaty.sumInsured gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-treaty.sum-insured.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(liabilityTreaty.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityTreaty.liabilityRef == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityTreaty.liabilityRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityTreaty.liabilityRef == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityTreaty.liabilityRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityTreaty.portOfLoading gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-treaty.port-of-loading.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityTreaty.taxAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-treaty.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityTreaty.quantity gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-treaty.quantity.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(liabilityTreaty.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityTreaty.contactEmail == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityTreaty.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityTreaty.ratePct == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityTreaty.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityTreaty.sumInsured gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-treaty.sum-insured.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(liabilityTreaty.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(liabilityTreaty.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(liabilityTreaty.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityTreaty.createdBy == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityTreaty.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(liabilityTreaty.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(liabilityTreaty.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
