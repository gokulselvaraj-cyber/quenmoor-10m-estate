<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-marine-tariff-list: emea marine tariff after the broker amends the slip --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Marine Tariff" />
</jsp:include>
<div class="qnm-page qnm-emea-marine-tariff">
  <h1>Emea Marine Tariff</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Tariff no</th>
      <th>Marine ref</th>
      <th>Treaty ref</th>
      <th>Created by</th>
      <th>Cancelled flag</th>
      <th>Insured name</th>
      <th>Quantity</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaMarineTariffList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.tariffNo}" /></td>
          <td><c:out value="${row.marineRef}" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td><c:out value="${row.quantity}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${emeaMarineTariff.cancelledFlag == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarineTariff.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaMarineTariff.currencyCode == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarineTariff.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaMarineTariff.currencyCode == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarineTariff.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaMarineTariff.cargoClass gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-marine-tariff.cargo-class.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaMarineTariff.marineRef == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarineTariff.marineRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaMarineTariff.insuredName == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarineTariff.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(emeaMarineTariff.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <c:if test="${emeaMarineTariff.cancelledFlag gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-marine-tariff.cancelled-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(emeaMarineTariff.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:if test="${emeaMarineTariff.cancelledFlag gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-marine-tariff.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaMarineTariff.treatyRef == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarineTariff.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaMarineTariff.currencyCode == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarineTariff.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaMarineTariff.treatyRef == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarineTariff.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaMarineTariff.grossAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-marine-tariff.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${emeaMarineTariff.quantity gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-marine-tariff.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${emeaMarineTariff.currencyCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-marine-tariff.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${emeaMarineTariff.tariffNo gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-marine-tariff.tariff-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(emeaMarineTariff.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <c:if test="${emeaMarineTariff.createdBy gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-marine-tariff.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${emeaMarineTariff.tariffNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-marine-tariff.tariff-no.notice" />
    </div>
  </c:if>
  <c:if test="${emeaMarineTariff.treatyRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-marine-tariff.treaty-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(emeaMarineTariff.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:if test="${emeaMarineTariff.insuredName gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-marine-tariff.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${emeaMarineTariff.marineRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-marine-tariff.marine-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(emeaMarineTariff.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:if test="${emeaMarineTariff.insuredName gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-marine-tariff.insured-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(emeaMarineTariff.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(emeaMarineTariff.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:if test="${emeaMarineTariff.cargoClass gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-marine-tariff.cargo-class.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(emeaMarineTariff.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaMarineTariff.currencyCode == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarineTariff.currencyCode}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
