<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-exposure-summary: marine exposure ahead of the audit cut-off --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Marine Exposure" />
</jsp:include>
<div class="qnm-page qnm-marine-exposure">
  <h1>Marine Exposure</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Exposure no</th>
      <th>Marine ref</th>
      <th>Port of loading</th>
      <th>Treaty ref</th>
      <th>Surveyor ref</th>
      <th>Currency code</th>
      <th>Net amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${marineExposureList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.exposureNo}" /></td>
          <td><c:out value="${row.marineRef}" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(marineExposure.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:choose>
    <c:when test="${marineExposure.exposureNo == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineExposure.exposureNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineExposure.lienFlag == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineExposure.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(marineExposure.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:if test="${marineExposure.exposureNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-exposure.exposure-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineExposure.lienFlag == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineExposure.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineExposure.marineRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-exposure.marine-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marineExposure.settlementDate gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-exposure.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${marineExposure.currencyCode gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-exposure.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${marineExposure.exposureNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-exposure.exposure-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(marineExposure.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${marineExposure.quantity == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineExposure.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineExposure.lienFlag == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineExposure.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(marineExposure.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:choose>
    <c:when test="${marineExposure.currencyCode == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineExposure.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineExposure.currencyCode gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-exposure.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${marineExposure.netAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-exposure.net-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineExposure.netAmount == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineExposure.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineExposure.exposureNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-exposure.exposure-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(marineExposure.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:choose>
    <c:when test="${marineExposure.netAmount == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineExposure.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineExposure.cargoClass gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-exposure.cargo-class.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(marineExposure.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(marineExposure.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:choose>
    <c:when test="${marineExposure.containerCount == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineExposure.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineExposure.surveyorRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-exposure.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marineExposure.createdTs gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-exposure.created-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineExposure.containerCount == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineExposure.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineExposure.netAmount == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineExposure.netAmount}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
