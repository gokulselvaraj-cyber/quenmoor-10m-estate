<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-transit-renewal-list: emea transit renewal for the claims handler queue --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Transit Renewal" />
</jsp:include>
<div class="qnm-page qnm-emea-transit-renewal">
  <h1>Emea Transit Renewal</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Renewal no</th>
      <th>Transit ref</th>
      <th>Voyage ref</th>
      <th>Treaty ref</th>
      <th>Container count</th>
      <th>Updated ts</th>
      <th>Effective date</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaTransitRenewalList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.renewalNo}" /></td>
          <td><c:out value="${row.transitRef}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${emeaTransitRenewal.treatyRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-transit-renewal.treaty-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="transitRef">Transit ref</label>
    <input type="text" id="transitRef" name="transitRef" value="${fn:escapeXml(emeaTransitRenewal.transitRef)}" />
    <span class="hint"><fmt:message key="hint.transit-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(emeaTransitRenewal.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(emeaTransitRenewal.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaTransitRenewal.quantity == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaTransitRenewal.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaTransitRenewal.voyageRef == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaTransitRenewal.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaTransitRenewal.effectiveDate gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-transit-renewal.effective-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(emeaTransitRenewal.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:if test="${emeaTransitRenewal.treatyRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-transit-renewal.treaty-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaTransitRenewal.effectiveDate == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaTransitRenewal.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaTransitRenewal.renewalNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-transit-renewal.renewal-no.notice" />
    </div>
  </c:if>
  <c:if test="${emeaTransitRenewal.effectiveDate gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-transit-renewal.effective-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaTransitRenewal.effectiveDate == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaTransitRenewal.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaTransitRenewal.deductibleAmount == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaTransitRenewal.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaTransitRenewal.createdBy gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-transit-renewal.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${emeaTransitRenewal.updatedTs gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-transit-renewal.updated-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaTransitRenewal.treatyRef == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaTransitRenewal.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaTransitRenewal.renewalNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-transit-renewal.renewal-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(emeaTransitRenewal.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:if test="${emeaTransitRenewal.transitRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-transit-renewal.transit-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaTransitRenewal.expiryDate gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-transit-renewal.expiry-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaTransitRenewal.createdBy == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaTransitRenewal.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(emeaTransitRenewal.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:if test="${emeaTransitRenewal.statusCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-transit-renewal.status-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="renewalNo">Renewal no</label>
    <input type="text" id="renewalNo" name="renewalNo" value="${fn:escapeXml(emeaTransitRenewal.renewalNo)}" />
    <span class="hint"><fmt:message key="hint.renewal-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="renewalNo">Renewal no</label>
    <input type="text" id="renewalNo" name="renewalNo" value="${fn:escapeXml(emeaTransitRenewal.renewalNo)}" />
    <span class="hint"><fmt:message key="hint.renewal-no" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaTransitRenewal.effectiveDate == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaTransitRenewal.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaTransitRenewal.statusCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-transit-renewal.status-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(emeaTransitRenewal.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:if test="${emeaTransitRenewal.renewalNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-transit-renewal.renewal-no.notice" />
    </div>
  </c:if>
  <c:if test="${emeaTransitRenewal.transitRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-transit-renewal.transit-ref.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
