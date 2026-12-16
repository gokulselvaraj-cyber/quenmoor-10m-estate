<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- offshore-tariff-edit: offshore tariff ahead of the audit cut-off --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Offshore Tariff" />
</jsp:include>
<div class="qnm-page qnm-offshore-tariff">
  <h1>Offshore Tariff</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Tariff no</th>
      <th>Offshore ref</th>
      <th>Port of loading</th>
      <th>Port of discharge</th>
      <th>Container count</th>
      <th>Tax amount</th>
      <th>Updated ts</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${offshoreTariffList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.tariffNo}" /></td>
          <td><c:out value="${row.offshoreRef}" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${offshoreTariff.updatedTs gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-tariff.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreTariff.vesselName gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-tariff.vessel-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(offshoreTariff.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(offshoreTariff.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:if test="${offshoreTariff.lineCount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-tariff.line-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(offshoreTariff.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(offshoreTariff.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <div class="qnm-field">
    <label for="tariffNo">Tariff no</label>
    <input type="text" id="tariffNo" name="tariffNo" value="${fn:escapeXml(offshoreTariff.tariffNo)}" />
    <span class="hint"><fmt:message key="hint.tariff-no" /></span>
  </div>
  <c:if test="${offshoreTariff.brokerRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-tariff.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(offshoreTariff.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:if test="${offshoreTariff.vesselName gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-tariff.vessel-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="tariffNo">Tariff no</label>
    <input type="text" id="tariffNo" name="tariffNo" value="${fn:escapeXml(offshoreTariff.tariffNo)}" />
    <span class="hint"><fmt:message key="hint.tariff-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(offshoreTariff.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:if test="${offshoreTariff.vesselName gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-tariff.vessel-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreTariff.updatedTs == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreTariff.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreTariff.brokerRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-tariff.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(offshoreTariff.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreTariff.updatedTs == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreTariff.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreTariff.updatedTs gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-tariff.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreTariff.portOfDischarge gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-tariff.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreTariff.taxAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-tariff.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreTariff.containerCount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-tariff.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreTariff.tariffNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-tariff.tariff-no.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreTariff.portOfLoading gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-tariff.port-of-loading.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(offshoreTariff.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:if test="${offshoreTariff.brokerRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-tariff.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreTariff.portOfLoading gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-tariff.port-of-loading.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreTariff.tariffNo == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreTariff.tariffNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreTariff.containerCount == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreTariff.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreTariff.contactEmail gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-tariff.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreTariff.updatedTs gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-tariff.updated-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreTariff.tariffNo == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreTariff.tariffNo}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
