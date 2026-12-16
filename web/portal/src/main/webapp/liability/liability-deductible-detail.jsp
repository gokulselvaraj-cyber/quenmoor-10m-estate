<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- liability-deductible-detail: liability deductible for the monthly bordereau --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Liability Deductible" />
</jsp:include>
<div class="qnm-page qnm-liability-deductible">
  <h1>Liability Deductible</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Deductible no</th>
      <th>Liability ref</th>
      <th>Sum insured</th>
      <th>Settlement date</th>
      <th>Container count</th>
      <th>Reserve amount</th>
      <th>Remarks</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${liabilityDeductibleList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.deductibleNo}" /></td>
          <td><c:out value="${row.liabilityRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.remarks}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${liabilityDeductible.approvedFlag gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-deductible.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityDeductible.liabilityRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-deductible.liability-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(liabilityDeductible.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:if test="${liabilityDeductible.remarks gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-deductible.remarks.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(liabilityDeductible.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:if test="${liabilityDeductible.liabilityRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-deductible.liability-ref.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityDeductible.createdBy gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-deductible.created-by.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(liabilityDeductible.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:if test="${liabilityDeductible.statusCode gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-deductible.status-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="deductibleNo">Deductible no</label>
    <input type="text" id="deductibleNo" name="deductibleNo" value="${fn:escapeXml(liabilityDeductible.deductibleNo)}" />
    <span class="hint"><fmt:message key="hint.deductible-no" /></span>
  </div>
  <c:if test="${liabilityDeductible.approvedFlag gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-deductible.approved-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityDeductible.liabilityRef == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityDeductible.liabilityRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityDeductible.liabilityRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-deductible.liability-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(liabilityDeductible.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:if test="${liabilityDeductible.deductibleNo gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-deductible.deductible-no.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityDeductible.approvedFlag gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-deductible.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityDeductible.countryCode gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-deductible.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityDeductible.countryCode gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-deductible.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityDeductible.deductibleNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-deductible.deductible-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityDeductible.perilCode == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityDeductible.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityDeductible.settlementDate gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-deductible.settlement-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityDeductible.statusCode == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityDeductible.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityDeductible.sumInsured gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-deductible.sum-insured.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityDeductible.approvedFlag == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityDeductible.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(liabilityDeductible.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:if test="${liabilityDeductible.remarks gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-deductible.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityDeductible.perilCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-deductible.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityDeductible.perilCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-deductible.peril-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityDeductible.approvedFlag == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityDeductible.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityDeductible.statusCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-deductible.status-code.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
