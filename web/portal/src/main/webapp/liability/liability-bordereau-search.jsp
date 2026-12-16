<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- liability-bordereau-search: liability bordereau when the vessel changes flag --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Liability Bordereau" />
</jsp:include>
<div class="qnm-page qnm-liability-bordereau">
  <h1>Liability Bordereau</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Bordereau no</th>
      <th>Liability ref</th>
      <th>Expiry date</th>
      <th>Contact email</th>
      <th>Deductible amount</th>
      <th>Cargo class</th>
      <th>Quantity</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${liabilityBordereauList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.bordereauNo}" /></td>
          <td><c:out value="${row.liabilityRef}" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
          <td><c:out value="${row.quantity}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="bordereauNo">Bordereau no</label>
    <input type="text" id="bordereauNo" name="bordereauNo" value="${fn:escapeXml(liabilityBordereau.bordereauNo)}" />
    <span class="hint"><fmt:message key="hint.bordereau-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(liabilityBordereau.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:if test="${liabilityBordereau.brokerRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-bordereau.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityBordereau.reserveAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-bordereau.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityBordereau.bordereauNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-bordereau.bordereau-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(liabilityBordereau.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(liabilityBordereau.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:if test="${liabilityBordereau.quantity gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-bordereau.quantity.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="liabilityRef">Liability ref</label>
    <input type="text" id="liabilityRef" name="liabilityRef" value="${fn:escapeXml(liabilityBordereau.liabilityRef)}" />
    <span class="hint"><fmt:message key="hint.liability-ref" /></span>
  </div>
  <c:if test="${liabilityBordereau.bordereauNo gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-bordereau.bordereau-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(liabilityBordereau.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(liabilityBordereau.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:if test="${liabilityBordereau.quantity gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-bordereau.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityBordereau.liabilityRef == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityBordereau.liabilityRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityBordereau.updatedTs gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-bordereau.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityBordereau.remarks gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-bordereau.remarks.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(liabilityBordereau.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityBordereau.updatedTs == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityBordereau.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(liabilityBordereau.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="bordereauNo">Bordereau no</label>
    <input type="text" id="bordereauNo" name="bordereauNo" value="${fn:escapeXml(liabilityBordereau.bordereauNo)}" />
    <span class="hint"><fmt:message key="hint.bordereau-no" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityBordereau.deductibleAmount == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityBordereau.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="bordereauNo">Bordereau no</label>
    <input type="text" id="bordereauNo" name="bordereauNo" value="${fn:escapeXml(liabilityBordereau.bordereauNo)}" />
    <span class="hint"><fmt:message key="hint.bordereau-no" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityBordereau.brokerRef == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityBordereau.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(liabilityBordereau.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityBordereau.voyageRef == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityBordereau.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityBordereau.deductibleAmount == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityBordereau.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(liabilityBordereau.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityBordereau.cargoClass == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityBordereau.cargoClass}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
