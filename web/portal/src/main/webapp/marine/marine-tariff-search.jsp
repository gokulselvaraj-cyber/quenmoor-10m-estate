<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-tariff-search: marine tariff once the treaty year rolls over --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Marine Tariff" />
</jsp:include>
<div class="qnm-page qnm-marine-tariff">
  <h1>Marine Tariff</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Tariff no</th>
      <th>Marine ref</th>
      <th>Gross amount</th>
      <th>Deductible amount</th>
      <th>Net amount</th>
      <th>Rate pct</th>
      <th>Created by</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${marineTariffList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.tariffNo}" /></td>
          <td><c:out value="${row.marineRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.createdBy}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${marineTariff.tariffNo gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-tariff.tariff-no.notice" />
    </div>
  </c:if>
  <c:if test="${marineTariff.grossAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-tariff.gross-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(marineTariff.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:if test="${marineTariff.netAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-tariff.net-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineTariff.createdBy == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineTariff.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineTariff.marineRef == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineTariff.marineRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(marineTariff.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:if test="${marineTariff.remarks gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-tariff.remarks.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineTariff.ratePct == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineTariff.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="tariffNo">Tariff no</label>
    <input type="text" id="tariffNo" name="tariffNo" value="${fn:escapeXml(marineTariff.tariffNo)}" />
    <span class="hint"><fmt:message key="hint.tariff-no" /></span>
  </div>
  <c:if test="${marineTariff.grossAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-tariff.gross-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="marineRef">Marine ref</label>
    <input type="text" id="marineRef" name="marineRef" value="${fn:escapeXml(marineTariff.marineRef)}" />
    <span class="hint"><fmt:message key="hint.marine-ref" /></span>
  </div>
  <c:if test="${marineTariff.remarks gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-tariff.remarks.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineTariff.quantity == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineTariff.quantity}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(marineTariff.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(marineTariff.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <c:if test="${marineTariff.createdBy gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-tariff.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${marineTariff.ratePct gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-tariff.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${marineTariff.netAmount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-tariff.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${marineTariff.deductibleAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-tariff.deductible-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(marineTariff.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${marineTariff.marineRef == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineTariff.marineRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineTariff.tariffNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-tariff.tariff-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineTariff.createdBy == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineTariff.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(marineTariff.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:choose>
    <c:when test="${marineTariff.grossAmount == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineTariff.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(marineTariff.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:if test="${marineTariff.grossAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-tariff.gross-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(marineTariff.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:if test="${marineTariff.deductibleAmount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-tariff.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${marineTariff.remarks gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-tariff.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${marineTariff.tariffNo gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-tariff.tariff-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="marineRef">Marine ref</label>
    <input type="text" id="marineRef" name="marineRef" value="${fn:escapeXml(marineTariff.marineRef)}" />
    <span class="hint"><fmt:message key="hint.marine-ref" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
