<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-marine-binder-list: emea marine binder for the claims handler queue --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Marine Binder" />
</jsp:include>
<div class="qnm-page qnm-emea-marine-binder">
  <h1>Emea Marine Binder</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Binder no</th>
      <th>Marine ref</th>
      <th>Broker ref</th>
      <th>Updated ts</th>
      <th>Sum insured</th>
      <th>Effective date</th>
      <th>Vessel name</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaMarineBinderList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.binderNo}" /></td>
          <td><c:out value="${row.marineRef}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.vesselName}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(emeaMarineBinder.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaMarineBinder.marineRef == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarineBinder.marineRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaMarineBinder.perilCode gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-marine-binder.peril-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(emeaMarineBinder.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaMarineBinder.settlementDate == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarineBinder.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaMarineBinder.settlementDate gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-marine-binder.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${emeaMarineBinder.sumInsured gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-marine-binder.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${emeaMarineBinder.portOfDischarge gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-marine-binder.port-of-discharge.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(emeaMarineBinder.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${emeaMarineBinder.perilCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-marine-binder.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${emeaMarineBinder.sumInsured gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-marine-binder.sum-insured.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaMarineBinder.createdTs == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarineBinder.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaMarineBinder.perilCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-marine-binder.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${emeaMarineBinder.createdTs gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-marine-binder.created-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaMarineBinder.portOfDischarge == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarineBinder.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(emeaMarineBinder.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:if test="${emeaMarineBinder.sumInsured gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-marine-binder.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${emeaMarineBinder.vesselName gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-marine-binder.vessel-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaMarineBinder.expiryDate == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarineBinder.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaMarineBinder.expiryDate == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarineBinder.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(emeaMarineBinder.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(emeaMarineBinder.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:if test="${emeaMarineBinder.binderNo gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-marine-binder.binder-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaMarineBinder.perilCode == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarineBinder.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaMarineBinder.marineRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-marine-binder.marine-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaMarineBinder.binderNo gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-marine-binder.binder-no.notice" />
    </div>
  </c:if>
  <c:if test="${emeaMarineBinder.effectiveDate gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-marine-binder.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${emeaMarineBinder.cancelledFlag gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-marine-binder.cancelled-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(emeaMarineBinder.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:if test="${emeaMarineBinder.binderNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-marine-binder.binder-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(emeaMarineBinder.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:if test="${emeaMarineBinder.cancelledFlag gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-marine-binder.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:if test="${emeaMarineBinder.createdTs gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-marine-binder.created-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaMarineBinder.cancelledFlag == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarineBinder.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
