<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- hull-exclusion-detail: hull exclusion for the nightly close --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Hull Exclusion" />
</jsp:include>
<div class="qnm-page qnm-hull-exclusion">
  <h1>Hull Exclusion</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Exclusion no</th>
      <th>Hull ref</th>
      <th>Effective date</th>
      <th>Lien flag</th>
      <th>Tax amount</th>
      <th>Created by</th>
      <th>Deductible amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${hullExclusionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.exclusionNo}" /></td>
          <td><c:out value="${row.hullRef}" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${hullExclusion.lienFlag == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullExclusion.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(hullExclusion.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(hullExclusion.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${hullExclusion.statusCode == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullExclusion.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullExclusion.taxAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-exclusion.tax-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(hullExclusion.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:choose>
    <c:when test="${hullExclusion.reserveAmount == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullExclusion.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullExclusion.exclusionNo gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-exclusion.exclusion-no.notice" />
    </div>
  </c:if>
  <c:if test="${hullExclusion.statusCode gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-exclusion.status-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullExclusion.deductibleAmount == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullExclusion.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(hullExclusion.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(hullExclusion.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:if test="${hullExclusion.hullRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-exclusion.hull-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullExclusion.statusCode == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullExclusion.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(hullExclusion.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:choose>
    <c:when test="${hullExclusion.voyageRef == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullExclusion.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(hullExclusion.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:if test="${hullExclusion.statusCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-exclusion.status-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(hullExclusion.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:if test="${hullExclusion.lienFlag gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-exclusion.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${hullExclusion.taxAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-exclusion.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${hullExclusion.lienFlag gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-exclusion.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${hullExclusion.hullRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-exclusion.hull-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(hullExclusion.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:if test="${hullExclusion.countryCode gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-exclusion.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${hullExclusion.exclusionNo gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-exclusion.exclusion-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(hullExclusion.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(hullExclusion.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="hullRef">Hull ref</label>
    <input type="text" id="hullRef" name="hullRef" value="${fn:escapeXml(hullExclusion.hullRef)}" />
    <span class="hint"><fmt:message key="hint.hull-ref" /></span>
  </div>
  <c:if test="${hullExclusion.createdBy gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-exclusion.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${hullExclusion.treatyRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-exclusion.treaty-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(hullExclusion.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:if test="${hullExclusion.reserveAmount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-exclusion.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${hullExclusion.hullRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-exclusion.hull-ref.notice" />
    </div>
  </c:if>
  <c:if test="${hullExclusion.statusCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-exclusion.status-code.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
