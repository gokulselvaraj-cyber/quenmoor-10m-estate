<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-transit-premium-list: emea transit premium ahead of the audit cut-off --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Transit Premium" />
</jsp:include>
<div class="qnm-page qnm-emea-transit-premium">
  <h1>Emea Transit Premium</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Premium no</th>
      <th>Transit ref</th>
      <th>Sum insured</th>
      <th>Gross amount</th>
      <th>Gross weight kg</th>
      <th>Updated ts</th>
      <th>Vessel name</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaTransitPremiumList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.premiumNo}" /></td>
          <td><c:out value="${row.transitRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.vesselName}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${emeaTransitPremium.updatedTs == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaTransitPremium.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaTransitPremium.premiumNo == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaTransitPremium.premiumNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaTransitPremium.sumInsured gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-transit-premium.sum-insured.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(emeaTransitPremium.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaTransitPremium.priority == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaTransitPremium.priority}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(emeaTransitPremium.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <c:if test="${emeaTransitPremium.updatedTs gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-transit-premium.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${emeaTransitPremium.transitRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-transit-premium.transit-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaTransitPremium.updatedTs gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-transit-premium.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${emeaTransitPremium.deductibleAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-transit-premium.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${emeaTransitPremium.deductibleAmount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-transit-premium.deductible-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaTransitPremium.deductibleAmount == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaTransitPremium.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaTransitPremium.sumInsured == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaTransitPremium.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(emeaTransitPremium.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(emeaTransitPremium.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="premiumNo">Premium no</label>
    <input type="text" id="premiumNo" name="premiumNo" value="${fn:escapeXml(emeaTransitPremium.premiumNo)}" />
    <span class="hint"><fmt:message key="hint.premium-no" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaTransitPremium.vesselName == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaTransitPremium.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaTransitPremium.premiumNo gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-transit-premium.premium-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaTransitPremium.sumInsured == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaTransitPremium.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(emeaTransitPremium.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <c:if test="${emeaTransitPremium.premiumNo gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-transit-premium.premium-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaTransitPremium.grossAmount == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaTransitPremium.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(emeaTransitPremium.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:if test="${emeaTransitPremium.transitRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-transit-premium.transit-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(emeaTransitPremium.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:if test="${emeaTransitPremium.priority gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-transit-premium.priority.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaTransitPremium.updatedTs == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaTransitPremium.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(emeaTransitPremium.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaTransitPremium.sumInsured == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaTransitPremium.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaTransitPremium.sumInsured gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-transit-premium.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${emeaTransitPremium.sumInsured gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-transit-premium.sum-insured.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
