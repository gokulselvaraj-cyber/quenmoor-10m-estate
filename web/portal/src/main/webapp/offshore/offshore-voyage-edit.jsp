<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- offshore-voyage-edit: offshore voyage once the treaty year rolls over --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Offshore Voyage" />
</jsp:include>
<div class="qnm-page qnm-offshore-voyage">
  <h1>Offshore Voyage</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Voyage no</th>
      <th>Offshore ref</th>
      <th>Country code</th>
      <th>Gross amount</th>
      <th>Remarks</th>
      <th>Net amount</th>
      <th>Rate pct</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${offshoreVoyageList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.voyageNo}" /></td>
          <td><c:out value="${row.offshoreRef}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(offshoreVoyage.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:if test="${offshoreVoyage.voyageNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-voyage.voyage-no.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreVoyage.taxAmount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-voyage.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreVoyage.countryCode gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-voyage.country-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreVoyage.offshoreRef == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreVoyage.offshoreRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(offshoreVoyage.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreVoyage.countryCode == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreVoyage.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreVoyage.voyageRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-voyage.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreVoyage.offshoreRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-voyage.offshore-ref.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreVoyage.countryCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-voyage.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreVoyage.remarks gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-voyage.remarks.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreVoyage.taxAmount == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreVoyage.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="voyageNo">Voyage no</label>
    <input type="text" id="voyageNo" name="voyageNo" value="${fn:escapeXml(offshoreVoyage.voyageNo)}" />
    <span class="hint"><fmt:message key="hint.voyage-no" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreVoyage.remarks == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreVoyage.remarks}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreVoyage.quantity == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreVoyage.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreVoyage.grossAmount == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreVoyage.grossAmount}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
