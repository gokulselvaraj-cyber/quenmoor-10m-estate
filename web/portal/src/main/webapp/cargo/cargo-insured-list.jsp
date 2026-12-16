<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- cargo-insured-list: cargo insured once the treaty year rolls over --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Cargo Insured" />
</jsp:include>
<div class="qnm-page qnm-cargo-insured">
  <h1>Cargo Insured</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Insured no</th>
      <th>Cargo ref</th>
      <th>Updated ts</th>
      <th>Country code</th>
      <th>Vessel name</th>
      <th>Broker ref</th>
      <th>Lien flag</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${cargoInsuredList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.insuredNo}" /></td>
          <td><c:out value="${row.cargoRef}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${cargoInsured.currencyCode gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-insured.currency-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoInsured.currencyCode == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoInsured.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoInsured.expiryDate gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-insured.expiry-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoInsured.surveyorRef == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoInsured.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoInsured.cargoRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-insured.cargo-ref.notice" />
    </div>
  </c:if>
  <c:if test="${cargoInsured.brokerRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-insured.broker-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoInsured.surveyorRef == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoInsured.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoInsured.lienFlag gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-insured.lien-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(cargoInsured.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoInsured.expiryDate == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoInsured.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(cargoInsured.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:if test="${cargoInsured.brokerRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-insured.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${cargoInsured.surveyorRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-insured.surveyor-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(cargoInsured.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(cargoInsured.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:if test="${cargoInsured.vesselName gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-insured.vessel-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoInsured.brokerRef == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoInsured.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(cargoInsured.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
