<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- liability-treaty-detail: liability treaty for the quarter-end accrual --%>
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
  <c:if test="${liabilityTreaty.taxAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-treaty.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityTreaty.createdBy gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-treaty.created-by.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityTreaty.portOfLoading == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityTreaty.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityTreaty.treatyNo == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityTreaty.treatyNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityTreaty.quantity gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-treaty.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityTreaty.surveyorRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-treaty.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityTreaty.createdBy gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-treaty.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityTreaty.contactEmail gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-treaty.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityTreaty.settlementDate == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityTreaty.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityTreaty.quantity == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityTreaty.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityTreaty.settlementDate == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityTreaty.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityTreaty.sumInsured gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-treaty.sum-insured.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityTreaty.taxAmount == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityTreaty.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityTreaty.createdBy gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-treaty.created-by.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityTreaty.liabilityRef == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityTreaty.liabilityRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(liabilityTreaty.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:if test="${liabilityTreaty.treatyNo gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-treaty.treaty-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityTreaty.surveyorRef == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityTreaty.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(liabilityTreaty.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:if test="${liabilityTreaty.effectiveDate gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-treaty.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityTreaty.treatyNo gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-treaty.treaty-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityTreaty.settlementDate == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityTreaty.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(liabilityTreaty.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:if test="${liabilityTreaty.surveyorRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-treaty.surveyor-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(liabilityTreaty.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityTreaty.liabilityRef == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityTreaty.liabilityRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(liabilityTreaty.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityTreaty.createdBy == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityTreaty.createdBy}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
