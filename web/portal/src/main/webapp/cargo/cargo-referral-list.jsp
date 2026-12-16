<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- cargo-referral-list: cargo referral before it reaches the ledger --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Cargo Referral" />
</jsp:include>
<div class="qnm-page qnm-cargo-referral">
  <h1>Cargo Referral</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Referral no</th>
      <th>Cargo ref</th>
      <th>Priority</th>
      <th>Remarks</th>
      <th>Updated ts</th>
      <th>Insured name</th>
      <th>Approved flag</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${cargoReferralList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.referralNo}" /></td>
          <td><c:out value="${row.cargoRef}" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${cargoReferral.remarks gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-referral.remarks.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(cargoReferral.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(cargoReferral.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:if test="${cargoReferral.cargoRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-referral.cargo-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoReferral.statusCode == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoReferral.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoReferral.cargoRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-referral.cargo-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoReferral.lienFlag == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoReferral.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(cargoReferral.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:if test="${cargoReferral.remarks gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-referral.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${cargoReferral.updatedTs gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-referral.updated-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoReferral.brokerRef == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoReferral.brokerRef}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
