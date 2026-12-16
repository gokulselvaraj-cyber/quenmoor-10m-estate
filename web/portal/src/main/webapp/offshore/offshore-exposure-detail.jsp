<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- offshore-exposure-detail: offshore exposure for the quarter-end accrual --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Offshore Exposure" />
</jsp:include>
<div class="qnm-page qnm-offshore-exposure">
  <h1>Offshore Exposure</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Exposure no</th>
      <th>Offshore ref</th>
      <th>Sum insured</th>
      <th>Peril code</th>
      <th>Port of loading</th>
      <th>Priority</th>
      <th>Tax amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${offshoreExposureList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.exposureNo}" /></td>
          <td><c:out value="${row.offshoreRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${offshoreExposure.exposureNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-exposure.exposure-no.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreExposure.contactEmail gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-exposure.contact-email.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(offshoreExposure.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreExposure.sumInsured == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreExposure.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreExposure.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-exposure.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreExposure.perilCode == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreExposure.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreExposure.perilCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-exposure.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreExposure.currencyCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-exposure.currency-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(offshoreExposure.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:if test="${offshoreExposure.offshoreRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-exposure.offshore-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(offshoreExposure.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:if test="${offshoreExposure.exposureNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-exposure.exposure-no.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreExposure.sumInsured gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-exposure.sum-insured.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreExposure.perilCode == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreExposure.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(offshoreExposure.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(offshoreExposure.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreExposure.portOfLoading == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreExposure.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreExposure.priority gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-exposure.priority.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreExposure.portOfLoading == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreExposure.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(offshoreExposure.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreExposure.portOfLoading == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreExposure.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(offshoreExposure.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:if test="${offshoreExposure.priority gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-exposure.priority.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreExposure.taxAmount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-exposure.tax-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreExposure.taxAmount == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreExposure.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreExposure.portOfLoading gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-exposure.port-of-loading.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreExposure.portOfLoading gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-exposure.port-of-loading.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreExposure.contactEmail == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreExposure.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreExposure.exposureNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-exposure.exposure-no.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreExposure.sumInsured gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-exposure.sum-insured.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(offshoreExposure.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreExposure.portOfLoading == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreExposure.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreExposure.exposureNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-exposure.exposure-no.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreExposure.exposureNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-exposure.exposure-no.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreExposure.priority gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-exposure.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(offshoreExposure.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:if test="${offshoreExposure.offshoreRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-exposure.offshore-ref.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
